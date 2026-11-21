"""Library code linked from the user's own library files in deps/, as the original's linker took it from them, or
compiled from a library's source committed in thirdparty/.

config/libraries.csv names each library and its path: for a proprietary one, the file of deps/ it's in, with that
file's sha256; for an open-source one, its folder of thirdparty/ (libjpeg, libpng, zlib; no sha256, as
tools/vendor-thirdparty.py checks the folder against the release), with the cl that compiles it (toolchain) and its
flags, its members then being the objects libsource.py makes of it (jutils.obj of jutils.c). config/libraries/<library>.csv
has a row per library function the exe has: its address, the label the rest of the build calls it by (none for one
that IDA took for part of the function before it, so that functions.csv has no row of its own for it), the member of
the archive and the section of that member it's in (numbered from 1, as dumpbin numbers them), the library's own name
for it, its slot's size and the fill after it. A member built with /Gy has a section per function; one built without
it has one .text for several of them, and then that section takes its first function's slot and the ones after it,
their rows naming the same section, and only the last fill counts. A file of asm/ that starts in a slot is replaced.
A row inside a section with no name of the library's is a label the asm left refers to, where IDA split a function (after
a call that doesn't return). A row with no label at a file's start is one whose label, IDA's name for it, is the
library's name for another function, and that nothing left refers to: the script would give that name to this address
over the library's own (the C runtime's _getenv, which IDA put on __getenv_lk).
A row whose path is tools/imports.py is the import tables, whose members that writes as the linker writes them from
import libraries (imports.obj, delayimp.obj).
config/libraries/<library>-data.csv has the library's data sections the same way (library-data.py writes it): a row
where each starts and one for each label of the asm inside it, as the rest of the build still calls the data by those,
with the library's name there if it has one. A common symbol (an uninitialised C global, which has no section) has
a row of section 0, as COFF numbers a common's: the symbol is its name, and the size the room the script gives it there,
as build.py does a compiled file's commons (dat10), the space before the next one included. Its own name is left an
undefined one, which its label in the references sends to that room.

Nothing of a library of deps/ is committed, and nothing of a library is changed but what the build has to: each member a row names is
taken out of the archive, its placed sections get the name the script places them by (.f<address>, as a compiled
function's), and the rest of it is discarded. What the placed code and data reference outside the placed sections is
the asm's (data the linker kept another object's copy of, the C runtime's, a constant the game has too):
config/libraries/<library>-references.csv gives each such symbol the asm's
label at its address, and the symbol is made an undefined one of that name, as build.ready_object does with a compiled
file's statics. A row with no member is for the name in every member, as an external is one name to all of them; one with
a member for that member's static. Imports (__imp_) are left as they are, as both builds have them by those names.
Data IDA gave no label of its own is a label and how far from it (unk_8793c8 - 8): the symbol is then named after both
(unk_8793c8-8), and the script says where that is. A common symbol (an uninitialised C global) is left an undefined
one, as the asm's .bss has it, or as the script gives it room where a row of section 0 says.
"""
import csv
import hashlib
import os
import struct
import sys

import coff
import imports
import libsource

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
LIBRARIES = os.path.join(ROOT, "config", "libraries.csv")
FOLDER = os.path.join(ROOT, "config", "libraries")
OBJ = os.path.join(ROOT, "build", "obj", "libraries")
ARCHIVE = b"!<arch>\n"
MEMBER_HEADER = 60
IMPORT_OBJECT = b"\0\0\xff\xff"
# members are named by the path they were built at, \qtml\buildresults\...\SoundShim.obj
BACKSLASH = "\\"
# <library>-data.csv has the data placed from the objects, as <library>.csv has the code (tools/library-data.py)
DATA_SUFFIX = "-data.csv"
CODE, DATA = "code", "data"
# the import tables are a library whose members imports.py writes, as the linker writes them from import libraries
GENERATED = "tools/imports.py"
# the section a row of a common has, as COFF numbers a common symbol's: it has none
COMMON = 0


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
    """Every library's functions and data by address, each row with its library and its kind."""
    rows = {}
    for library in libraries():
        for kind, suffix in ((CODE, ".csv"), (DATA, DATA_SUFFIX)):
            for row in read_file(os.path.join(FOLDER, library + suffix)):
                rows[int(row["address"], 16)] = dict(row, library=library, kind=kind)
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
        if key[2] == COMMON:
            # each common is a slot of its own, as a member's commons aren't one section
            key += (address,)
        found.setdefault(key, []).append(address)
    placed = {}
    for key, addresses in found.items():
        library, member, section = key[:3]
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


def library_members(row, wanted):
    """(name, data) of a library's members: an archive's, or for a folder of thirdparty/, the objects libsource.py
    compiles from the files wanted names."""
    if libsource.is_source(row["path"]):
        return sorted(libsource.objects(row, wanted).items())
    if row["path"] == GENERATED:
        return imports.members()
    return members(library_file(row))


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


def ready(obj, member, placed, references, aliased=frozenset()):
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
            offset = obj.table + index * coff.SYMBOL_SIZE
            aux = obj.data[offset + 17]
            obj.externalise(index, label_name(label))
            if aux:
                # a function's definition record (a vtable's ??_E that the linker folded into the ??_G placed): it
                # stays where it is, as the table counts it, emptied, as an undefined name has nothing to describe
                obj.data[offset + 17] = aux
                obj.data[offset + coff.SYMBOL_SIZE:offset + (1 + aux) * coff.SYMBOL_SIZE] = bytes(aux * coff.SYMBOL_SIZE)
        elif symbol["section"] > 0:
            sys.exit(f"{member}: {symbol['name']} is in a section that isn't placed, and has no row in the references")
        # an undefined one is an import, or another placed member's, or the link says it's missing
    for index, symbol in obj.symbols.items():
        if symbol["section"] > 0 and symbol["section"] - 1 not in placed and symbol["storage"] == coff.EXTERNAL:
            obj.localise(index)
        elif symbol["section"] > 0 and symbol["storage"] == coff.EXTERNAL and symbol["name"] in aliased \
                and not obj.sections[symbol["section"] - 1]["flags"] & coff.EXECUTE:
            # the game's code calls a string or constant of its own by this name too, which the script gives the
            # asm's copy: the exe can have both (D3DX's "GenuineIntel" at 87ae44, the game's at 8e27f0), so the
            # library's is its own, and the other members get to it by the references
            obj.localise(index)
        elif symbol["section"] == 0 and symbol["storage"] == coff.EXTERNAL and symbol["value"]:
            # a common one (an uninitialised C global, its size for a value), which the link would give room of its
            # own in .bss: the asm's .bss has it, so it's left an undefined one, which nothing here refers to (what
            # does has a row in the references)
            struct.pack_into("<I", obj.data, obj.table + index * coff.SYMBOL_SIZE + 8, 0)
            symbol["value"] = 0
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
    commons = {}
    for address, (library, member, section, _, _, _) in placed.items():
        sections = wanted.setdefault(library, {}).setdefault(member, {})
        if section == COMMON:
            commons.setdefault((library, member), []).append(address)
        else:
            sections[section - 1] = address
    objects = {}
    found = libraries()
    # and the labels the rows give, which the script defines too: IDA's __wctype is on the C runtime's __ctype
    # (88c3f8), so ctype.obj's own __wctype, which its __pwctype points at, has to stay the member's
    aliased = aliased_names() | {row["label"] for row in rows.values() if row["kind"] == DATA and row["label"]}
    for library, by_member in sorted(wanted.items()):
        references = {(row["member"], row["symbol"]): row["label"]
                      for row in read_file(os.path.join(FOLDER, library + "-references.csv"))}
        folder = os.path.join(OBJ, library)
        os.makedirs(folder, exist_ok=True)
        order = sorted(by_member)
        taken = set()
        for name, data in library_members(found[library], by_member):
            if name not in by_member or name in taken:
                continue
            taken.add(name)
            path = os.path.join(folder, f"{order.index(name):03d}-{name.replace(BACKSLASH, '/').rsplit('/', 1)[-1]}")
            member = path + f".{os.getpid()}.member"
            with open(member, "wb") as f:
                f.write(data)
            obj = coff.Object(member)
            os.remove(member)
            for address in commons.get((library, name), ()):
                check_common(obj, name, rows[address], address)
            if not by_member[name]:
                # only commons, which the script gives their room: nothing of the member is linked
                continue
            for section, address in by_member[name].items():
                code = rows[address]["kind"] == CODE
                if section >= len(obj.sections) or bool(obj.sections[section]["flags"] & coff.EXECUTE) != code:
                    sys.exit(f"{library}: {name} has no {'code' if code else 'data'} section {section + 1}, "
                             f"which {address:x} is in")
            check_symbols(obj, name, by_member[name], rows, placed)
            ready(obj, name, by_member[name], references, aliased)
            save(obj, path)
            for address in by_member[name].values():
                objects[address] = path
        for name in sorted(set(by_member) - taken):
            sys.exit(f"{library} has no member {name}")
    return objects


def check_common(obj, member, row, address):
    """Whether a row of section 0 is a common of its member, with room for it."""
    found = [s for s in obj.symbols.values() if s["name"] == row["symbol"] and s["section"] == 0
             and s["storage"] == coff.EXTERNAL and s["value"]]
    if len(found) != 1:
        sys.exit(f"{member} has no common {row['symbol']}, which {address:x} is")
    if found[0]["value"] > int(row["size"]):
        sys.exit(f"{member}'s {row['symbol']} is a common of {found[0]['value']} bytes, and {address:x} has "
                 f"{row['size']} for it")


def aliased_names():
    """The names config/aliases/ gives the asm's labels, which the script defines."""
    names = set()
    for folder, _, files in os.walk(os.path.join(ROOT, "config", "aliases")):
        for name in files:
            names.update(row["name"] for row in read_file(os.path.join(folder, name)))
    return names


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
            if not symbol:
                # a label of the asm's inside data, or inside code where IDA split a function the library has as
                # one (after a call that doesn't return), where the library has no name of its own
                continue
            at = [s["value"] for s in obj.symbols.values() if s["section"] == section + 1 and s["name"] == symbol]
            if at != [address - start]:
                sys.exit(f"{member}: {symbol} isn't at {address - start:#x} of section {section + 1}, where {address:x} is")


def label_name(label):
    """The name a reference's label goes by: itself, or for one with an offset, both run together."""
    return label.replace(" ", "")


def labels(rows=None):
    """What the rest of the build calls each function: the base the script places its section at, and where in it.
    Then where each label with an offset of the references is."""
    rows = read() if rows is None else rows
    lines = []
    offsets = set()
    for library in libraries():
        for row in read_file(os.path.join(FOLDER, library + "-references.csv")):
            if " " in row["label"]:
                offsets.add(row["label"])
    for label in sorted(offsets):
        base, sign, offset = label.split(" ")
        lines.append(f'"{label_name(label)}" = "{base}" {sign} {int(offset)};')
    for start, (_, _, _, _, _, addresses) in sorted(slots(rows).items()):
        for address in addresses:
            if rows[address]["label"]:
                lines.append(f'"{rows[address]["label"]}" = __placed_{section_name(start)[1:]} + {address - start};')
    return lines
