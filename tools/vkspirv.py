#!/usr/bin/env python3
"""The Vulkan renderer's SPIR-V for the clang-built Windows exe (#4724), compiled on the build's host.

usage: vkspirv.py [--out FILE]
       vkspirv.py --merge LOG [LOG ...]
       vkspirv.py --check LOG [LOG ...]

The Vulkan backend (port/linux/renderer/RWMBR/SDK/rq/vulkan) makes its shaders' Vulkan GLSL from the shader flags
RWMBR's emulation asks for (RQES2ShaderBuilder.cpp, then RQVKGLSL.cpp) and, on Linux, compiles it with shaderc at run
time. The Windows exe has no shaderc (the user's choice, 2026-12-01: nothing of glslang is built for Windows): its
backend looks each source's SPIR-V up in a table compiled here, keyed by the same hash of the source (SPIRVKey).

The flag sets are port/windows/renderer/vulkan-shaders.txt's: the sets the game asked for over recorded runs of the
Linux port ($GTASA_PORT_VULKAN_SHADER_LOG, which every Vulkan build writes; --merge adds a log's to the list), widened
by expand() along the flags that change with the scene rather than the mesh (the fog, the alpha test, the number of
directional lights). Every flag combination isn't an option: about 26 of the 32 bits change the source, and the
reachable sets alone are far too many to compile. The post effects' four custom shaders and the swap's pass are
always in.

How: port/windows/tools/spirv-sources.cpp, built with the host's C++ compiler ($GTASA_HOST_CXX, else host_compilers()'s)
together with RQES2ShaderBuilder.cpp and RQVKGLSL.cpp, writes each set's sources; the host's glslc (shaderc's:
$GTASA_GLSLC, else the PATH's; `nix-shell nix/linux-port-shell.nix` has it) compiles each source once, into a cache
(build/vkspirv/spv/, by key and glslc's version); the table, a C++ file, is written to --out (default
build/vkspirv/vk_spirv_table.cpp). The build fails if any listed set's source doesn't compile, so the table always
holds every set of the list: that, and --check, are the completeness checks. A set the exe meets that isn't in it gets
no shader (its draws are skipped), said in the renderer's log with its flags and kept in the cache folder's
vulkan/missing-shaders.txt, a log --merge reads.

--check: whether every set in the logs is in the table's sets (the list, expanded); exits 1 naming the missing ones.

modernrender.py calls table() for modern.py --link; without glslc or a host compiler the exe is linked without Vulkan.
"""
import argparse
import concurrent.futures
import hashlib
import os
import shutil
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
RENDERER = os.path.join(ROOT, "port", "linux", "renderer")
RQ = os.path.join(RENDERER, "RWMBR", "SDK", "rq")
LIST = os.path.join(ROOT, "port", "windows", "renderer", "vulkan-shaders.txt")
GENERATOR = os.path.join(ROOT, "port", "windows", "tools", "spirv-sources.cpp")
GENERATOR_UNITS = [GENERATOR, os.path.join(RQ, "es2", "RQES2ShaderBuilder.cpp"),
                   os.path.join(RQ, "vulkan", "RQVKGLSL.cpp")]
OUTPUT = os.path.join(ROOT, "build", "vkspirv")

# rq/RQShader.h's flags that expand() varies
ALPHATEST = 0x1
LIGHTING = 0x2
FOG = 0x400
DIRLIGHTS = 0xE000
DIRLIGHTSHIFT = 13
DIRLIGHTMAX = 7


def expand(flags):
    """The sets a recorded set stands for: the same mesh and material drawn under another scene's state. With and
    without fog (interiors, the front end), with and without the alpha test (its reference is a render state), and, lit,
    under every number of directional lights from none to seven (EmuShader::ReevaluateLightingFlags: the lights that
    are on)."""
    out = set()
    for fog in (0, FOG):
        for alpha in (0, ALPHATEST):
            base = (flags & ~(FOG | ALPHATEST)) | fog | alpha
            if base & LIGHTING:
                for lights in range(DIRLIGHTMAX + 1):
                    out.add((base & ~DIRLIGHTS) | (lights << DIRLIGHTSHIFT))
            else:
                out.add(base)
    return out


def read_flags(path):
    """The hexadecimal numbers of a list or a log, a line each ('#' starts a comment)."""
    found = []
    with open(path) as f:
        for line in f:
            text = line.split("#", 1)[0].strip()
            if text:
                found.append(int(text, 16))
    return found


def listed():
    return sorted(set(read_flags(LIST)))


def wanted():
    """Every set the table is made for: the list's, expanded."""
    out = set()
    for flags in listed():
        out |= expand(flags)
    return sorted(out)


def find_glslc():
    given = os.environ.get("GTASA_GLSLC")
    if given:
        return given if os.path.isfile(given) else None
    return shutil.which("glslc")


def host_compilers():
    """The host's C++ compiler command lines to try, in order: $GTASA_HOST_CXX; clang++ linking with lld and its own
    C++ runtime inside the program (in the devenv, whose unprefixed ld and as are mingw's binutils for the matching
    link, a host link needs lld); then clang++, c++ and g++ as they are."""
    given = os.environ.get("GTASA_HOST_CXX")
    if given:
        return [[given]]
    out = []
    clang = shutil.which("clang++")
    lld = shutil.which("ld.lld")
    for linker in (os.environ.get("GTASA_LLD_LINK"), shutil.which("lld-link")):
        if not lld and linker and os.path.isfile(os.path.join(os.path.dirname(linker), "ld.lld")):
            lld = os.path.join(os.path.dirname(linker), "ld.lld")
    if clang and lld and os.name != "nt":
        out.append([clang, f"--ld-path={lld}", "-static-libstdc++", "-static-libgcc"])
    for name in ("clang++", "c++", "g++"):
        if shutil.which(name):
            out.append([shutil.which(name)])
    return out


def run(command, what):
    result = subprocess.run(command, capture_output=True, text=True, errors="replace")
    if result.returncode:
        sys.exit(f"vkspirv.py: {what} failed:\n{result.stdout}{result.stderr}")
    return result.stdout


def generator(gl_include, folder):
    """spirv-sources, built for the host (again only when its sources changed), or None with no host compiler that
    builds it."""
    digest = hashlib.sha256()
    headers = [os.path.join(RQ, "vulkan", "RQVKGLSL.h"), os.path.join(RQ, "RQShader.h")]
    for path in GENERATOR_UNITS + headers:
        with open(path, "rb") as f:
            digest.update(f.read())
    exe = os.path.join(folder, "spirv-sources" + (".exe" if os.name == "nt" else ""))
    stamp = exe + ".sha256"
    if os.path.isfile(exe) and os.path.isfile(stamp) and open(stamp).read() == digest.hexdigest():
        return exe
    flags = ["-std=c++14", "-O1", "-w", f"-I{RENDERER}"] + ([f"-I{gl_include}"] if gl_include else [])
    for compiler in host_compilers():
        built = subprocess.run(compiler + flags + GENERATOR_UNITS + ["-o", exe], capture_output=True)
        # a program that runs: it prints its usage and exits 2 without arguments
        if built.returncode == 0 and subprocess.run([exe], capture_output=True).returncode == 2:
            with open(stamp, "w") as f:
                f.write(digest.hexdigest())
            return exe
    return None


def compile_sources(glslc, sources, cache):
    """{key: SPIR-V bytes} of each <key>.vert/.frag in sources, through the cache. A failure names the flags."""
    version = run([glslc, "--version"], "glslc --version").splitlines()[0].strip().replace(" ", "-")
    os.makedirs(cache, exist_ok=True)
    jobs = []
    for name in sorted(os.listdir(sources)):
        if not name.endswith((".vert", ".frag")):
            continue
        key, stage = name.split(".")
        target = os.path.join(cache, f"{key}.{stage}.{version}.spv")
        jobs.append((key, os.path.join(sources, name), target, stage))

    def one(job):
        key, source, target, stage = job
        if os.path.isfile(target):
            return None
        partial = target + f".{os.getpid()}"
        result = subprocess.run([glslc, "--target-env=vulkan1.3", f"-fshader-stage={stage}", "-o", partial, source],
                                capture_output=True, text=True, errors="replace")
        if result.returncode:
            return f"{os.path.basename(source)}: {result.stderr.strip()}"
        os.replace(partial, target)
        return None

    with concurrent.futures.ThreadPoolExecutor(os.cpu_count() or 4) as pool:
        failures = [failure for failure in pool.map(one, jobs) if failure]
    out = {}
    for key, _, target, _ in jobs:
        if os.path.isfile(target):
            with open(target, "rb") as f:
                out[key] = f.read()
    return out, failures


def write_table(path, spirv):
    lines = ["// written by tools/vkspirv.py (#4724): the Vulkan backend's precompiled SPIR-V, by its SPIRVKey",
             '#include "RWMBR/SDK/rq/vulkan/RQVKGLSL.h"', "", "namespace vk {", "", "namespace {"]
    keys = sorted(spirv, key=lambda key: int(key, 16))
    for i, key in enumerate(keys):
        data = spirv[key]
        words = [int.from_bytes(data[at:at + 4], "little") for at in range(0, len(data), 4)]
        lines.append(f"const uint32_t s{i}[] = {{")
        for at in range(0, len(words), 8):
            lines.append("    " + ", ".join(f"0x{word:08x}" for word in words[at:at + 8]) + ",")
        lines.append("};")
    lines += ["}  // namespace", "", "extern const SPIRVEntry spirvTable[] = {"]
    lines += [f"    {{0x{key}ull, s{i}, {len(spirv[key]) // 4}}}," for i, key in enumerate(keys)]
    lines += ["};", f"extern const unsigned spirvTableSize = {len(keys)};", "", "}  // namespace vk", ""]
    partial = path + ".tmp"
    with open(partial, "w") as f:
        f.write("\n".join(lines))
    os.replace(partial, path)


def table(out=None, gl_include=None, quiet=False):
    """Writes the table (out, else build/vkspirv/vk_spirv_table.cpp): (its path, a line saying what's in it), or
    (None, why there's none) when the host has no glslc or C++ compiler."""
    glslc = find_glslc()
    if not glslc:
        return None, "no glslc (shaderc's: $GTASA_GLSLC, or nix-shell nix/linux-port-shell.nix)"
    os.makedirs(OUTPUT, exist_ok=True)
    out = out or os.path.join(OUTPUT, "vk_spirv_table.cpp")
    exe = generator(gl_include, OUTPUT)
    if not exe:
        return None, "no C++ compiler for the host that builds port/windows/tools/spirv-sources.cpp ($GTASA_HOST_CXX)"
    sources = os.path.join(OUTPUT, "src")
    shutil.rmtree(sources, ignore_errors=True)
    os.makedirs(sources)
    sets = wanted()
    flags_file = os.path.join(OUTPUT, "flags.txt")
    with open(flags_file, "w") as f:
        f.write("".join(f"{flags:08x}\n" for flags in sets))
    run([exe, flags_file, sources], "spirv-sources")
    spirv, failures = compile_sources(glslc, sources, os.path.join(OUTPUT, "spv"))
    if failures:
        by_key = {}
        with open(os.path.join(sources, "manifest.tsv")) as f:
            for line in f:
                flags, stage, key = line.split()
                by_key.setdefault(f"{key}.{stage}", []).append(flags)
        report = []
        for failure in failures:
            name = failure.split(":", 1)[0]
            report.append(f"shader flags {', '.join(sorted(set(by_key.get(name, ['?']))))}: {failure}")
        sys.exit("vkspirv.py: shaders that don't compile:\n" + "\n".join(report))
    write_table(out, spirv)
    size = sum(len(data) for data in spirv.values())
    summary = (f"{len(listed())} listed flag sets, {len(sets)} with expand()'s, {len(spirv)} SPIR-V modules "
               f"({size / 1024:.0f} KiB)")
    if not quiet:
        print(f"vkspirv.py: {summary} in {os.path.relpath(out, ROOT)}")
    return out, summary


def main():
    parser = argparse.ArgumentParser(description=__doc__.split("\n\n")[0],
                                     formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--out", help="the table's C++ file (default build/vkspirv/vk_spirv_table.cpp)")
    parser.add_argument("--gl-include", help="a folder with GLES2/gl2.h (RQES2.h's), if the host compiler lacks it")
    parser.add_argument("--merge", nargs="+", metavar="LOG", help="add the logs' flag sets to the list")
    parser.add_argument("--check", nargs="+", metavar="LOG", help="whether the table covers the logs' flag sets")
    args = parser.parse_args()
    if args.merge or args.check:
        covered = set(wanted())
        logged = set()
        for log in args.merge or args.check:
            logged |= set(read_flags(log))
        missing = sorted(flags for flags in logged if flags not in covered and flags != 0xFFFFFFFF)
        if args.check:
            for flags in missing:
                print(f"{flags:08x} not in the table")
            print(f"{len(logged)} flag sets logged, {len(missing)} not in the table")
            sys.exit(1 if missing else 0)
        if missing:
            with open(LIST, "a") as f:
                f.write("".join(f"{flags:08x}\n" for flags in missing))
        print(f"{len(missing)} flag sets added to {os.path.relpath(LIST, ROOT)}")
        return
    path, summary = table(args.out, args.gl_include)
    if not path:
        sys.exit(f"vkspirv.py: {summary}")


if __name__ == "__main__":
    main()
