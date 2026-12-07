"""The link of modern.py's objects into gta_sa.exe for 32-bit Windows (#4684, #3741): `modern.py --link`.

What's linked:

- **The objects**: every file of src/ as clang compiled it (modern.py's build/modern/obj/), in their names' order, then
  EXTRA_UNITS: the units only this build has. Nothing else of the original's link is needed: the order doesn't
  matter, and HASP4's code (the original's dongle check, which nothing in src/ calls) isn't linked.
- **libjpeg, libpng and zlib** compiled by clang from thirdparty/ (their original releases, #2745) with the game's
  patches applied (libsource.py: thirdparty/prepared/'s copies for libjpeg and libpng), each with the defines the
  game's build gives it (THIRDPARTY_FLAGS), into an archive of its own, so that only what the game uses comes in.
- **The resources**: src/Game/win/gta_sa.rc compiled by deps/'s VC7 rc.exe (compile_resources): the device selection
  dialog with the renderer's list (#4686) and the icon. lld-link converts the .res itself, as cvtres would.
- **The libraries** as archives: d3dx9.lib, DirectInput's, QuickTime's and the GUID libraries from deps/, the import
  libraries of IMPORT_LIBRARIES (the Platform SDK's, DirectX 9's, Ogg Vorbis's and EAX's), DELAYIMP for /DELAYLOAD,
  and the C runtime last.
- **The C runtime is VC7's** LIBCMT and LIBCPMT, with OLDNAMES (CRT_LIBRARIES): modern.py's C++ flags keep clang's
  objects to what VC7's runtime has (no thread-safe statics, no sized delete, no exceptions or RTTI), and src/ is
  written against VC7's headers. A modern CRT (the UCRT) would need VC7's STL and CRT headers replaced for every file,
  which only the x64 build does (#4473, #4559). The objects' own /DEFAULTLIB (clang's lower-case libcmt.lib) are
  dropped with /NODEFAULTLIB and the libraries given by path, which finds them on a file system that has case.
- **The renderers** (modernrender.py, #4688): the D3D9 units' objects are renamed copies, and RWMBR's OpenGL and
  Vulkan renderer and the dispatcher between them come after EXTRA_UNITS.

The linker is LLVM's lld-link (--lld-link, GTASA_LLD_LINK, else lld-link on the PATH: the devenv has it; else the one
next to clang or in LLVM's Windows installer's folder, which has lld-link.exe, #4713), which reads clang's objects and
VC7's libraries. The image is relocatable (no /FIXED), as a debugger or a mod loader may want, with /DEBUG's PDB next
to the exe. /SAFESEH:NO, as VC7's objects have no safe exception handler tables.

It writes build/modern/gta_sa.exe (build/modern-opt/ with --opt), its map and PDB, and link.rsp, the command line,
and the exe's symbols file from that map, gta_sa.symbols.txt (linksymbols.py, #4750).
"""
import hashlib
import os
import re
import shutil
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import libsource  # noqa: E402
import linksymbols  # noqa: E402
import modernrender  # noqa: E402
import vc7  # noqa: E402

ROOT = vc7.ROOT
FULL_OUTPUT = bool(os.environ.get("GTASA_FULL_OUTPUT"))
# the units only this build links, after src/'s, as files of the repository modern.py compiles with src/'s flags (their
# own -I given in EXTRA_INCLUDES). The renderers (#4688) aren't among them: modernrender.py compiles those with the
# Linux port's flags
EXTRA_UNITS = []
EXTRA_INCLUDES = []
# VC7's C runtime and C++ library, and OLDNAMES (the CRT's names without their underscore, which clang's objects ask
# for as cl's do), given by path last
CRT_LIBRARIES = [os.path.join(vc7.VC7, "LIB", name) for name in ("LIBCMT.LIB", "LIBCPMT.LIB", "OLDNAMES.LIB")]
DELAYIMP = os.path.join(vc7.VC7, "LIB", "DELAYIMP.LIB")
# the start-up code: wincrt0.obj's WinMainCRTStartup, given as an object of its own ahead of the others. lld-link reads
# the libraries before it looks for the entry point, and LIBCMT's crt0.obj (mainCRTStartup) defines __amsg_exit too,
# which RenderWare's objects ask for first: crt0.obj would come in for it and clash with wincrt0.obj
STARTUP = "build\\intel\\mt_obj\\wincrt0.obj"
FLAGS = ["/NOLOGO", "/MACHINE:X86", "/SUBSYSTEM:WINDOWS", "/ENTRY:WinMainCRTStartup", "/BASE:0x400000",
         "/STACK:0x200000,0x1000", "/HEAP:0x200000,0x1000", "/OPT:NOREF", "/INCREMENTAL:NO", "/SAFESEH:NO", "/NODEFAULTLIB", "/ERRORLIMIT:0",
         "/DEMANGLE:NO",
         "/DELAYLOAD:d3d9.dll", "/DELAYLOAD:DINPUT8.dll", "/DELAYLOAD:DSOUND.dll", "/DELAYLOAD:DDRAW.dll"]
# the flags whose value is a path, quoted in the response file (run)
PATH_FLAGS = ("/OUT:", "/MAP:", "/PDB:")
# lld-link's undefined symbol error, with /DEMANGLE:NO: "undefined symbol: name"
UNDEFINED = re.compile(r"undefined symbol: (\S+)$", re.M)
# the libraries of thirdparty/ the game links, as the game's build compiled them: libjpeg as C++ with the game's
# unsigned char, libpng with RenderWare's options (and zlib's headers, libsource.INCLUDES)
THIRDPARTY_FLAGS = {
    "libjpeg": (["-funsigned-char"], True),
    "libpng": (["-DPNG_USER_MEM_SUPPORTED", "-DPNG_NO_STDIO", "-DPNG_NO_PROGRESSIVE_READ", "-DPNG_NO_WRITE_tIME"], False),
    "zlib": ([], False),
}
# the archives of deps/ the game takes code from (D3DX, DirectInput's GUIDs, QuickTime's movie player, DirectShow's
# GUIDs, the Platform SDK's)
ARCHIVES = ["dx90bsdk/sdk/Lib/d3dx9.lib", "dx90bsdk/sdk/Lib/dxguid.lib", "dx90bsdk/sdk/Lib/strmiids.lib",
            "qt6sdk/QT6 SDK (Win)/Interfaces & Libraries/QTDevWin/Libraries/qtmlClient.lib", "vc7/PLATFORMSDK/lib/Uuid.Lib"]
# the import libraries the game's imports come from, by folder of deps/
IMPORT_LIBRARIES = [
    ("vc7/PLATFORMSDK/lib", ["AdvAPI32.Lib", "Gdi32.Lib", "Kernel32.Lib", "Ole32.Lib", "User32.Lib", "WinMM.Lib",
                             "WS2_32.Lib"]),
    ("dx90bsdk/sdk/Lib", ["d3d9.lib", "ddraw.lib", "dinput8.lib", "dsound.lib"]),
    ("oggvorbis-win32sdk-1.0.1/lib", ["vorbisfile.lib"]),
    ("eax-unified/lib", ["eax.lib"]),
]
RESOURCE_SCRIPT = os.path.join(ROOT, "src", "Game", "win", "gta_sa.rc")
RESOURCE_ICON = os.path.join(ROOT, "src", "Game", "win", "gta_sa.ico")
RESOURCE_FOLDER = os.path.join(ROOT, "build", "rsrc")


def tail(text, size):
    """The end of a tool's output to print: all of it with GTASA_FULL_OUTPUT."""
    return text if FULL_OUTPUT else text[-size:]


def lld_link(given, clang=None):
    """The lld-link to run: given, GTASA_LLD_LINK, the PATH's, or the one next to clang or in LLVM's Windows
    installer's folder (vc7.llvm_tool)."""
    path = given or os.environ.get("GTASA_LLD_LINK") or vc7.llvm_tool("lld-link", clang)
    if not path or not shutil.which(path):
        sys.exit("no lld-link: install LLVM's lld (the devenv has it; LLVM's Windows installer has lld-link.exe), or "
                 "give --lld-link or GTASA_LLD_LINK")
    return path


def compile_resources():
    """The resources' .res: the script compiled by deps/'s VC7 rc.exe, with the icon copied next to it first. Done again
    only when the script or the icon changed. The x64 exe links the same .res (a .res has no machine)."""
    resource = os.path.join(RESOURCE_FOLDER, "gta_sa.res")
    os.makedirs(RESOURCE_FOLDER, exist_ok=True)
    with open(RESOURCE_SCRIPT, "rb") as f:
        script = f.read()
    with open(RESOURCE_ICON, "rb") as f:
        icon = f.read()
    digest = hashlib.sha256(script + b"\0" + icon).hexdigest()
    stamp = resource + ".sha256"
    if os.path.exists(resource) and os.path.exists(stamp) and open(stamp).read() == digest:
        return resource
    for name, data in (("gta_sa.rc", script), ("gta_sa.ico", icon)):
        with open(os.path.join(RESOURCE_FOLDER, name), "wb") as f:
            f.write(data)
    for path in (stamp, resource):
        if os.path.exists(path):
            os.remove(path)
    result = vc7.run("RC.EXE", ["/fo", "gta_sa.res", "gta_sa.rc"], RESOURCE_FOLDER)
    if result.returncode or not os.path.exists(resource):
        sys.exit(f"rc.exe failed on {os.path.relpath(RESOURCE_SCRIPT, ROOT)}: {result.stdout[-1500:]}")
    with open(stamp, "w") as f:
        f.write(digest)
    return resource


def thirdparty_archives(linker, compile_flags, folder):
    """Compiles libjpeg, libpng and zlib with clang from libsource.py's files into folder/<library>/, each into an
    archive (lld-link /lib). Gives the archives."""
    found = []
    for library, (extra, cpp) in sorted(THIRDPARTY_FLAGS.items()):
        files = libsource.files(library)
        for include in libsource.INCLUDES.get(library, []):
            for name, data in libsource.read_folder(include).items():
                if name.endswith(".h"):
                    files.setdefault(name, data)
        source = os.path.join(folder, library, "source")
        output = os.path.join(folder, library, "obj")
        shutil.rmtree(source, ignore_errors=True)
        shutil.rmtree(output, ignore_errors=True)
        os.makedirs(source)
        os.makedirs(output)
        for name, data in files.items():
            with open(os.path.join(source, name), "wb") as f:
                f.write(data)
        objects = []
        for name in libsource.sources(library):
            target = os.path.join(output, name[:-2] + ".obj")
            command = compile_flags(cpp) + extra + [f"-I{source}", "-c", "-o", target, os.path.join(source, name)]
            result = subprocess.run(command, capture_output=True, text=True, errors="replace")
            if result.returncode:
                print(result.stderr[-3000:], end="")
                sys.exit(f"{library}'s {name} didn't compile with clang")
            objects.append(target)
        archive = os.path.join(folder, library, library + ".lib")
        result = subprocess.run([linker, "/lib", "/nologo", f"/out:{archive}"] + objects, capture_output=True,
                                text=True, errors="replace")
        if result.returncode:
            print(result.stdout + result.stderr, end="")
            sys.exit(f"lld-link /lib failed on {library}")
        found.append(archive)
    return found


def inputs(objects_folder, output, compile_flags):
    """The objects lld-link is given: src/'s and EXTRA_UNITS' (the D3D9 set's renamed), the renderers' and the
    resources."""
    compiled = {name[:-4]: os.path.join(objects_folder, name) for name in sorted(os.listdir(objects_folder))
                if name.endswith(".obj")}
    extra = [source.replace("/", "_").rsplit(".", 1)[0] for source in EXTRA_UNITS]
    objects = [path for stem, path in compiled.items() if stem not in extra] + [compiled[stem] for stem in extra]
    # the renderers (modernrender.py, #4688): the D3D9 units' objects as the D3D9 set's, and RWMBR's set after them
    d3d9 = [compiled[source.replace("/", "_").rsplit(".", 1)[0]] for source in modernrender.D3D9_UNITS]
    render = modernrender.objects(compile_flags(True)[0], compile_flags, objects_folder, output, d3d9,
                                  [path for path in objects if path not in d3d9])
    renamed = dict(zip(d3d9, render[:len(d3d9)]))
    objects = [renamed.get(path, path) for path in objects] + render[len(d3d9):]
    # the resources: the device selection dialog with the renderer's choice (#4686)
    return objects + [compile_resources()]


def members(path):
    """An archive's members, as (name, data), with their long names, but for the import objects, which hold no code."""
    with open(path, "rb") as f:
        data = f.read()
    if not data.startswith(b"!<arch>\n"):
        sys.exit(f"{path} isn't an archive")
    position, names = 8, b""
    while position + 60 <= len(data):
        header = data[position:position + 60]
        name = header[:16].rstrip()
        size = int(header[48:58])
        body = data[position + 60:position + 60 + size]
        position += 60 + size + (size & 1)
        if name == b"//":
            names = body
        elif name == b"/":
            continue
        elif name[:1] == b"/" and name[1:].isdigit():
            start = int(name[1:])
            end = min(i for i in (names.find(b"\0", start), names.find(b"/\n", start), len(names)) if i >= 0)
            yield names[start:end].decode("latin-1"), body
        elif body[:4] != b"\0\0\xff\xff":
            yield name.decode("latin-1").rstrip("/"), body


def startup(output):
    """LIBCMT's STARTUP member, written into output."""
    for name, data in members(CRT_LIBRARIES[0]):
        if name == STARTUP:
            path = os.path.join(output, "wincrt0.obj")
            with open(path, "wb") as f:
                f.write(data)
            return path
    sys.exit(f"{os.path.relpath(CRT_LIBRARIES[0], ROOT)} has no {STARTUP}")


def deps_path(path):
    return os.path.join(ROOT, "deps", *path.split("/"))


def import_libraries():
    return [deps_path(f"{folder}/{name}") for folder, names in IMPORT_LIBRARIES for name in names]


def run(linker, objects, libraries_, flags, output):
    rsp = os.path.join(output, "link.rsp")
    # every path in quotes, a flag's too (/OUT:"C:\Users\A Name\..."): a folder may have spaces. UTF-8, which lld-link
    # reads a response file as, whatever the host's code page
    quoted = [f'{flag.split(":", 1)[0]}:"{flag.split(":", 1)[1]}"' if flag.startswith(PATH_FLAGS) else flag
              for flag in flags]
    with open(rsp, "w", encoding="utf-8", newline="\n") as f:
        f.write("\n".join(quoted + [f'"{path}"' for path in objects + libraries_]) + "\n")
    result = subprocess.run([linker, "@" + rsp], capture_output=True, text=True, errors="replace")
    return result.returncode, result.stdout + result.stderr


def without_type_servers(libraries_, output):
    """libraries_, each that has a PDB of its name beside it given as a copy in output's lib folder instead. VC7's
    LIBCMT.LIB and LIBCPMT.LIB were compiled with /Zi, their objects' types in a PDB of the library's name
    (f:\\vs70builds\\...\\libcmt.pdb), which lld-link also looks for beside the library: on Windows, which matches file
    names without case, it finds deps\\vc7\\LIB\\LIBCMT.PDB (deps/ made from the original downloads or an install
    keeps it; the prepared zip leaves .pdb files out), a VS.NET 2002 PDB it can't read, and stops ("Type server does not
    have TPI stream", #4713, tried on Windows). Elsewhere the name's case keeps it from being found, and the debug
    information is left out with a warning, as it is from the copy."""
    folder = os.path.join(output, "lib")
    given = []
    for path in libraries_:
        if os.path.exists(os.path.splitext(path)[0] + ".pdb"):
            os.makedirs(folder, exist_ok=True)
            copy = os.path.join(folder, os.path.basename(path))
            if not os.path.exists(copy) or os.path.getmtime(copy) < os.path.getmtime(path):
                shutil.copy2(path, copy)
            path = copy
        given.append(path)
    return given


def link(linker, objects_folder, output, compile_flags):
    """Links build/modern's objects into output/gta_sa.exe."""
    objects = inputs(objects_folder, output, compile_flags)
    objects.insert(0, startup(output))
    archives = thirdparty_archives(linker, compile_flags, os.path.join(output, "thirdparty"))
    libs = without_type_servers(archives + [deps_path(path) for path in ARCHIVES] + import_libraries() + [DELAYIMP] +
                                CRT_LIBRARIES, output)
    exe = os.path.join(output, "gta_sa.exe")
    flags = FLAGS + [f"/OUT:{exe}", f"/MAP:{exe[:-4]}.map", "/DEBUG", f"/PDB:{exe[:-4]}.pdb"]
    code, log = run(linker, objects, libs, flags, output)
    with open(os.path.join(output, "link.log"), "w") as f:
        f.write(log)
    if code:
        print(tail(log, 3000), end="")
        names = sorted(set(UNDEFINED.findall(log)))
        if names:
            sys.exit(f"lld-link failed: {len(names)} names nothing defines, which need defining in src/")
        sys.exit("lld-link failed")
    warnings = [line for line in log.splitlines() if "warning" in line]
    print(f"linked {os.path.relpath(exe, ROOT)} ({len(objects)} objects, {len(warnings)} warnings in link.log)")
    # its symbols file, from its own map (#4750)
    if not linksymbols.run(exe):
        sys.exit(1)
    return exe
