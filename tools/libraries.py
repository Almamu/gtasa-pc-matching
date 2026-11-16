"""Library code linked from the user's own library files in deps/, as the original's linker took it from them.

config/libraries.csv names each library, the file of deps/ it's in and that file's sha256. config/libraries/<library>.csv
has a row per library function the exe has: its address, the label the rest of the build calls it by (none for one
that IDA took for part of the function before it, so that functions.csv has no row of its own for it), the member of
the archive and the section of that member it's in (numbered from 1, as dumpbin numbers them), the library's own name
for it, its slot's size and the fill after it. A member built with /Gy has a section per function; one built without
it has one .text for several of them, and then that section takes its first function's slot and the ones after it,
their rows naming the same section, and only the last fill counts. A file of asm/ that starts in a slot is replaced.

Nothing of a library is committed, and nothing of it is changed but what the build has to: each member a row names is
taken out of the archive, its placed sections get the name the script places them by (.f<address>, as a compiled
function's), and the rest of it is discarded. What the placed code references outside the placed sections is still
the asm's, the library's data above all: config/libraries/<library>-references.csv gives each such symbol the asm's
label at its address, and the symbol is made an undefined one of that name, as build.ready_object does with a compiled
file's statics. A row with no member is for the name in every member, as an external is one name to all of them; one with
a member for that member's static. Imports (__imp_) are left as they are, as both builds have them by those names.

A library with a toolchain in its row is a source release instead, its file the release's archive: its members are its
C files, compiled at the link with that toolchain and the row's flags, each /I{other} in them naming another library's
sources. Only the archive's top folder's .c and .h files are taken out of it, into build/, and the objects are kept
there by what made them.
"""
import concurrent.futures
import csv
import hashlib
import os
import shutil
import struct
import sys
import tarfile
import tempfile

import coff
import vc7

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
LIBRARIES = os.path.join(ROOT, "config", "libraries.csv")
FOLDER = os.path.join(ROOT, "config", "libraries")
OBJ = os.path.join(ROOT, "build", "obj", "libraries")
ARCHIVE = b"!<arch>\n"
MEMBER_HEADER = 60
IMPORT_OBJECT = b"\0\0\xff\xff"
# members are named by the path they were built at, \qtml\buildresults\...\SoundShim.obj
BACKSLASH = "\\"
TOOLCHAINS = {"vc6": vc7.VC6, "vc7": vc7.VC7}
SOURCE_FILES = (".c", ".h")


def libraries():
    """config/libraries.csv by library."""
    with open(LIBRARIES) as f:
        return {row["library"]: row for row in csv.DictReader(f)}


def read_file(path):
    if not os.path.exists(path):
        return []
    with open(path) as f:
        return list(csv.DictReader(f))


def read():
    """Every library's functions by address, each row with its library."""
    rows = {}
    for library in libraries():
        for row in read_file(os.path.join(FOLDER, library + ".csv")):
            rows[int(row["address"], 16)] = dict(row, library=library)
    return rows


def section_name(address):
    return f".f{address & 0xffffff:06x}"


def slots(rows=None):
    """The placed sections by the address of their first function: (library, member, section, the slot's size, its fill,
    and the addresses of the functions in it)."""
    rows = read() if rows is None else rows
    found = {}
    for address in sorted(rows):
        row = rows[address]
        key = (row["library"], row["member"], int(row["section"]))
        found.setdefault(key, []).append(address)
    placed = {}
    for (library, member, section), addresses in found.items():
        for before, after in zip(addresses, addresses[1:]):
            if before + int(rows[before]["size"]) != after:
                sys.exit(f"{library}: {after:x} is in the section of {addresses[0]:x}, but doesn't come right after {before:x}")
        size = addresses[-1] + int(rows[addresses[-1]]["size"]) - addresses[0]
        placed[addresses[0]] = (library, member, section, size, rows[addresses[-1]]["fill"], addresses)
    return placed


def members(path):
    """An archive's members, as (name, data), with their long names, but for the import objects, which hold no code."""
    with open(path, "rb") as f:
        data = f.read()
    if data[:len(ARCHIVE)] != ARCHIVE:
        sys.exit(f"{path} isn't an archive")
    position = len(ARCHIVE)
    names = b""
    while position + MEMBER_HEADER <= len(data):
        header = data[position:position + MEMBER_HEADER]
        name = header[:16].rstrip()
        size = int(header[48:58])
        body = data[position + MEMBER_HEADER:position + MEMBER_HEADER + size]
        position += MEMBER_HEADER + size + (size & 1)
        if name == b"//":
            names = body
        elif name == b"/":
            continue
        elif name[:1] == b"/" and name[1:].isdigit():
            start = int(name[1:])
            end = min(i for i in (names.find(b"\0", start), names.find(b"/\n", start), len(names)) if i >= 0)
            yield names[start:end].decode("latin-1"), body
        elif body[:4] != IMPORT_OBJECT:
            yield name.decode("latin-1").rstrip("/"), body


def library_file(row):
    """A library's file in deps/, checked, or a clear stop where it isn't there or isn't the one the rows are for."""
    path = os.path.join(ROOT, "deps", *row["path"].split("/"))
    if not os.path.exists(path):
        sys.exit(f"{os.path.relpath(path, ROOT)} isn't there: {row['library']}'s code is linked from it. "
                 "tools/fetch-deps.sh and extract-deps.sh put it there, as does package-deps.py's zip")
    with open(path, "rb") as f:
        digest = hashlib.sha256(f.read()).hexdigest()
    if digest != row["sha256"]:
        sys.exit(f"{os.path.relpath(path, ROOT)} isn't the library config/libraries.csv is for: its sha256 is {digest}")
    return path


def publish(temporary, path):
    """Moves a finished folder into place, unless another link put it there first."""
    try:
        os.rename(temporary, path)
    except OSError:
        if not os.path.isdir(path):
            raise
        shutil.rmtree(temporary, ignore_errors=True)


def source_folder(library, row):
    """A source release's .c and .h files, out of its archive into build/: only regular files of its top folder, by
    their names, so that nothing in it can write anywhere else."""
    folder = os.path.join(OBJ, library, "source-" + row["sha256"][:16])
    if os.path.isdir(folder):
        return folder
    os.makedirs(os.path.dirname(folder), exist_ok=True)
    temporary = tempfile.mkdtemp(prefix="source.", dir=os.path.dirname(folder))
    with tarfile.open(library_file(row)) as archive:
        for entry in archive.getmembers():
            parts = entry.name.split("/")
            if entry.isfile() and len(parts) == 2 and parts[1].endswith(SOURCE_FILES):
                with archive.extractfile(entry) as f, open(os.path.join(temporary, parts[1]), "wb") as out:
                    out.write(f.read())
    publish(temporary, folder)
    return folder


def compiled(library, found, names):
    """A source release's members compiled: (name, data) for each of names."""
    row = found[library]
    flags = row["flags"].split()
    key = [row["toolchain"], row["sha256"], row["flags"]]
    for other in found:
        tag = "{" + other + "}"
        if any(tag in flag for flag in flags):
            key.append(found[other]["sha256"])
            folder = vc7.winpath(source_folder(other, found[other]))
            flags = [flag.replace(tag, folder) for flag in flags]
    source = source_folder(library, row)
    folder = os.path.join(OBJ, library, "compiled-" + hashlib.sha256("\0".join(key).encode()).hexdigest()[:16])
    if not all(os.path.exists(os.path.join(folder, name[:-2] + ".obj")) for name in names):
        temporary = tempfile.mkdtemp(prefix="compiled.", dir=os.path.dirname(folder))

        def compile_one(name):
            if not os.path.exists(os.path.join(source, name)):
                return f"{library} has no {name}"
            result = vc7.run("CL.EXE", ["/nologo", "/c", *flags, f"/Fo{name[:-2]}.obj", vc7.winpath(os.path.join(source, name))],
                             temporary, TOOLCHAINS[row["toolchain"]])
            if result.returncode or not os.path.exists(os.path.join(temporary, name[:-2] + ".obj")):
                return f"{library}'s {name} didn't compile:\n{result.stdout[-2000:]}"
            return None

        with concurrent.futures.ThreadPoolExecutor(vc7.JOBS) as pool:
            problems = [problem for problem in pool.map(compile_one, sorted(names)) if problem]
        if problems:
            shutil.rmtree(temporary, ignore_errors=True)
            sys.exit("\n".join(problems))
        if os.path.isdir(folder):
            # an earlier link of fewer members
            shutil.rmtree(folder, ignore_errors=True)
        publish(temporary, folder)
    for name in sorted(names):
        with open(os.path.join(folder, name[:-2] + ".obj"), "rb") as f:
            yield name, f.read()


def library_members(library, found, names):
    """A library's members that names has, as (name, data): from its archive, or compiled from its source release."""
    if found[library].get("toolchain"):
        return compiled(library, found, names)
    return members(library_file(found[library]))


def ready(obj, member, placed, references):
    """A member with its placed sections named for the script, what they reference outside them pointed at the asm's
    labels, and the rest discarded. placed is {section index: address}."""
    used = {i for section in placed for _, i, _ in obj.sections[section]["relocations"]}
    for index, symbol in obj.symbols.items():
        if index not in used:
            continue
        home = symbol["section"] - 1
        if symbol["section"] > 0 and home in placed:
            continue
        label = references.get((member, symbol["name"])) or references.get(("", symbol["name"]))
        if label:
            if obj.data[obj.table + index * coff.SYMBOL_SIZE + 17]:
                sys.exit(f"{member}: {symbol['name']} has auxiliary records, and can't be made a label of the asm")
            obj.externalise(index, label)
        elif symbol["section"] > 0:
            sys.exit(f"{member}: {symbol['name']} is in a section that isn't placed, and has no row in the references")
        # an undefined one is an import, or another placed member's, or the link says it's missing
    for index, symbol in obj.symbols.items():
        if symbol["section"] > 0 and symbol["section"] - 1 not in placed and symbol["storage"] == coff.EXTERNAL:
            obj.localise(index)
    for i, section in enumerate(obj.sections):
        header = section["header"]
        if i in placed:
            # the slot is the script's to pad, from wherever it's put
            flags = struct.unpack_from("<I", obj.data, header + 36)[0] & ~coff.ALIGNMENT | coff.ALIGN_1
            struct.pack_into("<I", obj.data, header + 36, flags)
            obj.rename(i, section_name(placed[i]))
        else:
            obj.rename(i, coff.UNUSED)


def write(rows=None):
    """Takes the members the rows name out of their libraries and readies them. Returns {address of a slot: the
    object's path}."""
    rows = read() if rows is None else rows
    placed = slots(rows)
    wanted = {}
    for address, (library, member, section, _, _, _) in placed.items():
        wanted.setdefault(library, {}).setdefault(member, {})[section - 1] = address
    objects = {}
    found = libraries()
    for library, by_member in sorted(wanted.items()):
        references = {(row["member"], row["symbol"]): row["label"]
                      for row in read_file(os.path.join(FOLDER, library + "-references.csv"))}
        folder = os.path.join(OBJ, library)
        os.makedirs(folder, exist_ok=True)
        order = sorted(by_member)
        taken = set()
        for name, data in library_members(library, found, set(by_member)):
            if name not in by_member or name in taken:
                continue
            taken.add(name)
            stem = os.path.splitext(name.replace(BACKSLASH, '/').rsplit('/', 1)[-1])[0]
            path = os.path.join(folder, f"{order.index(name):03d}-{stem}.obj")
            member = path + f".{os.getpid()}.member"
            with open(member, "wb") as f:
                f.write(data)
            obj = coff.Object(member)
            os.remove(member)
            for section, address in by_member[name].items():
                if section >= len(obj.sections) or not obj.sections[section]["flags"] & coff.EXECUTE:
                    sys.exit(f"{library}: {name} has no code section {section + 1}, which {address:x} is in")
            check_symbols(obj, name, by_member[name], rows, placed)
            ready(obj, name, by_member[name], references)
            save(obj, path)
            for address in by_member[name].values():
                objects[address] = path
        for name in sorted(set(by_member) - taken):
            sys.exit(f"{library} has no member {name}")
    return objects


def save(obj, path):
    """Writes a readied member, unless it's there already as it is: other links of the worktree, try-func.py's, may be
    reading it."""
    temporary = path + f".{os.getpid()}.partial"
    obj.save(temporary)
    with open(temporary, "rb") as f:
        data = f.read()
    if os.path.exists(path):
        with open(path, "rb") as f:
            if f.read() == data:
                os.remove(temporary)
                return
    try:
        os.replace(temporary, path)
    except PermissionError:
        # on Windows, a file another link has open can't be replaced
        os.remove(temporary)
        sys.exit(f"{os.path.relpath(path, ROOT)} is in use by another link, and isn't what this one needs: run it again")


def check_symbols(obj, member, placed, rows, slot_rows):
    """Whether each function is where its row says in its section, by the library's own name for it."""
    for section, start in placed.items():
        for address in slot_rows[start][5]:
            symbol = rows[address]["symbol"]
            at = [s["value"] for s in obj.symbols.values() if s["section"] == section + 1 and s["name"] == symbol]
            if at != [address - start]:
                sys.exit(f"{member}: {symbol} isn't at {address - start:#x} of section {section + 1}, where {address:x} is")


def labels(rows=None):
    """What the rest of the build calls each function: the base the script places its section at, and where in it."""
    rows = read() if rows is None else rows
    lines = []
    for start, (_, _, _, _, _, addresses) in sorted(slots(rows).items()):
        for address in addresses:
            if rows[address]["label"]:
                lines.append(f'"{rows[address]["label"]}" = __placed_{section_name(start)[1:]} + {address - start};')
    return lines
