# IDE projects

Visual Studio projects for building the game from the IDE (ROADMAP.md, Phase 3; #3740, #3739). VS.NET 2002's
(`vs2002/`, below) is a native solution that compiles the game itself. The others are NMake (Makefile) projects:
Visual Studio doesn't compile anything itself. Build, Rebuild and Clean run the repository's build with the
compilers in `deps/` (cl 13 for the game, VC6 SP5 for RenderWare, ML 7), so no old Visual Studio has to be installed,
and its errors show in the IDE's error list.

| Folder | Open | For |
|---|---|---|
| `vs2005/` | `gtasa.sln` (`gtasa.vcproj`) | Visual Studio 2005 (and 2008, which converts it) |
| `vs2010/` | `gtasa.sln` (`gtasa.vcxproj`) | Visual Studio 2010 |
| `vs2025/` | `gtasa.sln` (`gtasa.vcxproj`) | Visual Studio 2012 and later: 2017, 2019, 2022, 2026. It takes whatever toolset the installed one has, as an NMake project uses none of it |
| `vs2002/` | `gtasa.sln` (`gtasa.vcproj`, `game.vcproj`, `renderware.vcproj`) | VS.NET 2002, native: see [below](#vsnet-2002-vs2002-3739) |


## Configurations

The user's configurations (2026-11-30): **Compact**, the SecuROM-matching build, which has only that one, and
**Normal**, the game with no SecuROM pass, in a matching and a 32-bit non-matching configuration.

| Configuration | Build runs | Gives (what the debugger starts) |
|---|---|---|
| **Compact** | `tools/build.py --compact` | `build\gta_sa.exe`, the compact exe (and the same file as `build\gta_sa_original.exe`): byte for byte `config/gta_sa.sha256`, the SecuROM pass over every dual and equivalent function. Ends in `matches`, or an error for each function that differs, on its source file |
| **NormalMatching** | `tools/build.py` | `build\gta_sa_normal.exe`, the normal exe: the same link with no SecuROM pass, each dual and equivalent function cl's code in its slot. Held to `config/gta_sa_normal.sha256`, and to the compact exe outside the pass's slots, so it makes the compact exe too. Ends in `matches` if both are |
| **NormalX32** | `tools/link7.py --nonmatching` | `build\link7\gta_sa_nonmatching.exe`: everything in `src/`, drafts included, linked by VS.NET 2002's LINK 7.0 with nothing at a fixed place, so code can grow, shrink or change. Nothing is compared, and it isn't tested at run time. It was NonMatching |
| **Modern** (NMake projects only) | `tools/modern.py --link` | `build\modern\gta_sa.exe` and its PDB: everything in `src/` compiled by clang at `-O0` and linked by lld-link, with the D3D9, OpenGL and Vulkan renderers, for the IDE's debugger ([the link](#the-link---link-4684), [on Windows](#on-windows-with-llvms-installer-4713)) |
| **ModernOpt** (NMake projects only) | `tools/modern.py --link --opt` | `build\modern-opt\gta_sa.exe` and its PDB: the same at clang's `-O2` |

**Normal x64**, a 64-bit build with a modern compiler, is for later: there's no configuration or code for it yet
(#4421, and [a modern compiler](#a-modern-compiler-3741) for the first step).

Modern and ModernOpt build the same game as NormalX32 with LLVM's clang and lld-link instead of VS.NET 2002's cl and
LINK, so they need LLVM installed (not an old Visual Studio), and like NormalX32 a matching build first, for the
objects' order and the resources. VS.NET 2002's solution hasn't them.

NormalX32 takes the objects' order from a matching build's map, so build **Compact once first** in a fresh checkout
(it says so if you haven't).

### Changing the code in NormalX32

NormalX32 needs no change to `config/`: change a function, add functions, static functions and globals to a file,
or add a file, and it links. What config/ has (`matched/`, `data/`, `labels/`, `aliases/`, `functions.csv`,
`link.txt`) is the matching build's, where each function and variable has the original's address; LINK lays out
NormalX32 by itself, in the matching build's object order, and keeps all of each object (`/OPT:NOREF`). A file of
`src\` the matching build has nothing of (a new one) is compiled with `NONMATCHING` and linked after every other
object of the game's. For a new file:

- **NMake projects**: nothing to do, link7.py finds it in `src\`. To see it in the IDE's file list, `git add` it and
  run `python tools\gen-ide.py` (it lists the files git tracks).
- **vs2002**: the game project has to compile it: `git add` it and run `python tools\gen-ide.py`, then reload the
  solution (or add it to `game` by hand). The link says `no object in ... for src/...` if it wasn't compiled.

build.py's own non-matching link (`build.py --nonmatching`, GNU ld) isn't NormalX32's. It places every section by
`config/` and so refuses what isn't there: a new function or static function another unit or a call needs
(`undefined reference to`), a new global (`...'s section in ... is N bytes, and config/data/ has M for it`), a new
file. No CSV edit fixes that, as a row is an address of the original's. It stays one of the gates for the tree's own
code (with `link7.py --nonmatching --check`, which compares the two).

### Which linker, today and after the switch

build.py links with GNU ld until LINK 7.0's link matches; then `LINK7_BY_DEFAULT = True` in `tools/build.py` makes
LINK 7.0 its link (`--ld` gives ld's again) (ROADMAP.md, Phase 2, #3736). The projects follow that one constant:
`tools/ide.py` reads it for the NMake projects, and `tools/gen-ide.py` for VS.NET 2002's solution, which is written
again (and committed) in the change that flips it.

| Project, configuration | Today (`LINK7_BY_DEFAULT = False`) | After the switch (`True`) |
|---|---|---|
| NMake (vs2005, vs2010, vs2025), **Compact**, **NormalMatching** | `build.py --compact`, `build.py`: cl 13 and VC6 from `deps\`, GNU ld, postlink.py's passes, the exes checked | the same but LINK 7.0 links (`build.py --link7` today): from the checked-in response file `link/gta_sa.rsp` (#4816), `/DEBUG` and `/PDBALTPATH`, the LIBCMT copy, then postlink.py's passes |
| NMake, **NormalX32** | `link7.py --nonmatching` (LINK's link, `build\link7\gta_sa_nonmatching.exe`) | `build.py --nonmatching` alone, which is LINK's link then (`build.py --nonmatching --link7` today) |
| vs2002, **Compact**, **NormalMatching** | gtasa runs `build.py --compact` or `build.py`, as the NMake projects do; game and renderware aren't built | VS.NET 2002's own build: what **CompactLink7** and **NormalMatchingLink7** are today |
| vs2002, **CompactLink7**, **NormalMatchingLink7** | game and renderware compiled by VS.NET 2002 (cl 13) and VC6 without `NONMATCHING` (their Matching configuration, the same for both), then gtasa's link step, LINK 7.0 as `link7.py --matching` links (`link7.py --matching --compiled`), and its post-build step, postlink.py's passes and the checks (`--compact` for CompactLink7): see [below](#vsnet-2002-vs2002-3739) | gone: they're Compact and NormalMatching |
| vs2002, **NormalX32** | game and renderware compiled with `NONMATCHING` (their NonMatching configuration), then `link7.py --nonmatching --compiled` | the same |

GNU ld is needed today by Compact and NormalMatching (build.py); after the switch by nothing the projects run. Until `link7.py --matching` matches (the function order, #3750), the Link7
configurations and `build.py --link7` end in `doesn't match`, as `link7.py --matching` does: that's the link, not
the projects.

All of it is `ide\ide.cmd <build|rebuild|clean> <Compact|NormalMatching|NormalX32|Modern|ModernOpt>`, which runs
`tools\ide.py`. That
works from any `cmd.exe` too.

- **Errors.** cl's, ML's and LINK's messages are passed through whole (`GTASA_FULL_OUTPUT`), and they're already in the
  `file(line) : error C2065: ...` form the error list reads. What the build itself reports is put in that form:
  `GTASA0001` an executable that doesn't match, `GTASA0002` a function whose bytes differ (double-click goes to its
  file), `GTASA0003` ld's errors, `GTASA0004` any other failure, `GTASA0005`-`0009` a missing prerequisite (`0009`: no clang or lld-link for
  Modern). clang's own messages (Modern, ModernOpt) are `file(line,col): error: ...`, which the error list reads too:
  `modern.py` runs with `--verbose` there, so a file that doesn't compile has its diagnostics in it.
- **Clean** removes what the configuration's build wrote (executables, maps, objects, LINK's output), but not the
  compile cache in `build\compiled`, which is keyed by content and can't be stale, so **Rebuild** only recompiles what
  changed. Delete `build\` for a build from nothing. Compact's and NormalMatching's Clean also remove `build\obj`,
  which NormalX32, Modern and ModernOpt need, so build Compact again after it. Modern's and ModernOpt's Clean remove
  `build\modern` and `build\modern-opt`; `modern.py` has no cache, so each of their builds compiles everything.
- **Debugging** starts the configuration's exe with `deps\game` as its working directory (VS2010 and later; in
  VS2005 and VS.NET 2002 set it in the project's Debugging properties). There are no symbols, only the maps (`build\obj\*.map`,
  `build\link7\gta_sa_nonmatching.map`), except in Modern and ModernOpt: lld-link's PDB is next to the exe, with
  clang's CodeView of every file of `src/` (types, locals, lines), for breakpoints and stepping in the source (tried in
  Visual Studio 2026: [not tried yet](#not-tried-yet) has what was).
- **IntelliSense** gets `src\`, the SDKs' headers in `deps\` and `src\Game\precompiled.h` as a forced include, with
  `NONMATCHING` defined in NormalX32.

## VS.NET 2002: `vs2002/` (#3739)

The native solution: VS.NET 2002 compiles the game itself, with its own cl 13.00.9466, as the original was built.
It assumes VS.NET 2002 is installed. Open `vs2002\gtasa.sln`. Its three projects, in the solution's five
configurations (three after the switch: CompactLink7 and NormalMatchingLink7 are Compact and NormalMatching then,
and build.py's go). game and renderware have two configurations of their own, NonMatching (for NormalX32) and
Matching (for the other four), as Compact and NormalMatching compile `src/` the same way:

| Project | Type | NormalX32 | CompactLink7, NormalMatchingLink7 | Compact, NormalMatching (today) |
|---|---|---|---|---|
| `game` | Static library (`ConfigurationType="4"`) | Every game file of `src\Game\`, compiled by VS.NET 2002's cl with build.py's flags (`/O2 /Gy /GX /MT /J`, `/DNONMATCHING`), and the precompiled header as build.py makes it: `src\Game\win\event.cpp` is the "Create Precompiled Header" file (build.py's `PCH_CREATOR`) and `precompiled_c.c` the C files' (build.py's `PCH_UNIT`), `/Yc` with no name, through their `#pragma hdrstop` right after the forced include `Game/precompiled.h`, every other file `/FI` and `/Yu` of it, but for build.py's `NO_PCH_UNITS` (#3750), each "Not Using Precompiled Headers" with `ForcedIncludeFiles="$(NoInherit)"`, so neither. `/X` and the include path give cl `deps\`'s headers in build.py's order, not the installed Visual Studio's directories. Objects in `build\ide\vs2002\NonMatching\game` | Its `Matching` configuration: the same without `NONMATCHING`, as build.py's matching build compiles every file, into `build\ide\vs2002\Matching\game` | Not built |
| `renderware` | Utility (`ConfigurationType="10"`) | Every `.c` of `src\RenderWare\` compiled by VC6 SP5's cl from `deps\vc6`, a custom build step per file with build.py's flags (`/O2 /Gy /GX /MT /G5 /Ob2`). VS.NET 2002 can't use another compiler as its own, and a custom build step keeps a file's own compile, its errors and its rebuild-when-changed in the IDE, which a Makefile project wouldn't | Its `Matching` configuration: the same without `/DNONMATCHING`, into `build\ide\vs2002\Matching\renderware` | Not built |
| `gtasa` | NormalX32, Compact and NormalMatching: Makefile (`ConfigurationType="0"`); the Link7 ones: Utility (`"10"`) | Links: `ide.cmd build NormalX32 --compiled build\ide\vs2002\NonMatching`, which is `link7.py --nonmatching --compiled ...`: LINK 7.0 links the two projects' objects (in the matching build's object order, with asm/'s, the resources, RenderWare's archives and the import libraries) into `build\link7\gta_sa_nonmatching.exe` | **The link**, the project's custom build step: `ide.cmd link Compact --compiled build\ide\vs2002\Matching` (or `NormalMatching`), which is `link7.py --matching --compiled ... --only-link`: LINK 7.0 links the two projects' objects exactly as `link7.py --matching` links build.py's (the same order, asm/'s objects and weak externals, the same flags, `/DEBUG` with `/PDBALTPATH`, the LIBCMT copy) into `build\link7\gta_sa.exe` and its map. **The post-build step**: `ide.cmd postlink Compact --compiled ...`, `--only-passes --compact`: postlink.py's passes, for `build\link7\gta_sa_original.exe` (held to `config/gta_sa.sha256`), the SecuROM pass sizing cl's code from the projects' objects; NormalMatchingLink7's, without `--compact`, also gives `build\link7\gta_sa_normal.exe` (held to `config/gta_sa_normal.sha256` and to the compact one outside the pass's slots); a function that differs is an error on its source file | `ide.cmd build Compact` or `NormalMatching`, the matching build (`tools/build.py --compact` or `tools/build.py`, GNU ld), as the NMake projects do. **Temporary**, until build.py links with LINK 7.0 (#3736) |

**Why the link isn't VS.NET 2002's own linker tool (a `VCLinkerTool`).** What LINK is given (the objects in the
original's order, asm/'s objects among them, the weak externals of `config/aliases/` each after the object that asks
for it, RenderWare's archives, the import libraries made from `config/imports/`, the LIBCMT copy) is worked out by
link7.py from the matching build's layout, and it changes whenever a function matches (its asm/ object goes). A
linker tool can only have it in the project file, which follows the file list alone, or in a response file of its
own, and neither works: VS.NET 2002 gives LINK its options in a response file it writes (`link.exe @RSP...`), and
LINK 7.0 doesn't read a response file named inside another (`@inputs.rsp` there is `LNK1181: cannot open input
file '@...'`, tried under wine). A wildcard (`objs\*.obj`) LINK expands in the folder's order, which is the file
system's (not sorted under wine). So the link stays link7.py's, run by the project as a custom build step, until
Phase 2 makes those inputs build products the project can name. Its output is a file nothing writes
(`$(IntDir)\links-every-build`), so VS.NET 2002 runs it at every build: LINK's inputs are more than the two
projects' objects (asm/, config/, the libraries), and VS.NET 2002 can't see when those change. Linking takes about
10 seconds. The LINK.EXE it runs is `deps\vc7\BIN`'s (VS.NET 2002's, with its MSPDB70.DLL and MSOBJ10.DLL), as for
every link of link7.py's, not the installed one's.

The Link7 configurations need a matching build's map first, as NormalX32 does: **build Compact once** (it says so
if you haven't; until the switch that's build.py with GNU ld; after it, Compact is this build itself, so run
`ide\ide.cmd build Compact` once from a command prompt, which is build.py with LINK 7.0). Until `link7.py --matching` matches,
its post-build step ends in `doesn't match`, with an error on each function's file, as `link7.py --matching` does.
Played under wine (journal 2026-11-25, ide2), the two projects' Matching objects linked this way give the same
exes, byte for byte, as `link7.py --matching` on build.py's objects.

NormalX32 defines `NONMATCHING` in every file, where build.py --nonmatching defines it only in files with something
not matching: the project doesn't change as functions get matched. Only two headers test it (Camera.h, d3d9raster.h),
and neither changes a layout. Played under wine with the flags the projects give, 462 of the 467 objects are
link7.py --nonmatching's own but for the paths cl writes in them and its label numbers; the other 5 (Camera.cpp,
Stats.cpp, Events.cpp, PedGroup.cpp, d3d9convrt.c) are count-fragile files whose functions all match, which build.py
compiles without `NONMATCHING`: Camera.h's and d3d9raster.h's extra declarations move their
symbol numbers. That's still a non-matching build that links.

Build **Compact once first**, as for the NMake projects: link7.py takes the objects' order from its map. The
NormalX32 and Link7 links themselves need no GNU ld; today's Compact and NormalMatching builds still do.

What's left for the maintainer on Windows, as none of it could be tried here (VS.NET 2002 is in `deps\vsnet2002` only
as its installer, and nothing was installed): loading the solution and the three projects in VS.NET 2002; whether
`ConfigurationType="4"` is a static library and `"10"` a Utility project in 7.00 (the samples confirm 0, 1, 2 and 10,
the wizards name typeStaticLibrary; 4 is VCProjectEngine's value for it); the /Yc units being built before the
files that use them; the custom build steps running from the project's folder; the IDE's command lines being the
ones the journal entries (2026-11-23, vs02; 2026-11-25, ide2) played under wine; and in the Link7 ones, gtasa's
project-level custom build step running at every build (its output is never written) before its post-build step.

## The post-build step

What no linker gives the game's exe is `tools/postlink.py`, which runs on any linked exe and its map, ld's or LINK
7.0's (#3737). `build.py` runs it on each of its links, `link7.py --matching` on LINK's, and VS.NET 2002's
Link7 configurations (Compact and NormalMatching after the switch) as gtasa's post-build step, through `link7.py
--matching --compiled ... --only-passes`, which runs it on the link the step before made. By hand, that's:

```bat
python tools\postlink.py <LINK's exe> <its /MAP> build\gta_sa.exe --objects <the game's object folder>
python tools\postlink.py <LINK's exe> <its /MAP> build\gta_sa_normal.exe --normal build\gta_sa.exe --objects <the game's object folder>
```

One link gives both exes. The first is the compact exe, held to `config/gta_sa.sha256`; the second, with `--normal`,
is the normal one, with every pass but the SecuROM one, held to `config/gta_sa_normal.sha256` and to the compact exe
it names outside the pass's slots. Each step exits 1 if its exe isn't that, so the IDE reports a failed build. In
order, it runs:

| Pass | Tool | What it does | Needs |
|---|---|---|---|
| iat | `tools/iat.py` | writes the dump's IAT (`config/import-tables.csv`'s `dumped` values) over the linker's, after checking that each slot is the same import | the linker's IAT with the original's imports in the original's order |
| delay names | `postlink.py` | writes the delay-load hint/name table's two padding bytes the dump has (`config/libraries/imports-padding.csv`) over the linker's | the linker's table with the original's names in the original's order |
| debug records | `postlink.py` | zeroes LINK 7.0's /DEBUG records, the debug directory and the CodeView record, as the original's are (ld's link has none) | nothing |
| securom | `tools/securom.py` | SecuROM's re-encoding of the dual and equivalent functions, for the compact exe only (not with `--normal`) | each function's address from the map; for LINK's map, the size of its code from its object, which is why it takes `--objects` |
| header | `tools/fix-pe-header.py` | the game's headers, `config/pe-header.bin` | the original's section layout; it warns if the link's is different |
| truncate | `postlink.py` | ends the file where those headers say it ends, dropping the uninitialised data ld writes | nothing |

A library member's object is found by its member name (`game:File.obj` is `File.obj` in the folder). Both of
build.py's naming (`src_Game_..._File.obj`) and an IDE's (`File.obj`) work. `--keep-going` skips a pass that refuses
the link and runs the rest, for measuring a link that doesn't match yet. Today's LINK 7.0 output
(`tools/link7.py`) is like that, as ROADMAP.md's Phase 2 says.

## Modding: the symbols file

Every configuration's link writes a symbols file next to its exe, from that link's own output (`tools/linksymbols.py`,
#4750): Compact and NormalMatching `build/gta_sa.symbols.txt` and `build/gta_sa_normal.symbols.txt` (also
`build/link7/gta_sa_original.symbols.txt` and `gta_sa_normal.symbols.txt` for the Link7 configurations' exes, the
same addresses), NormalX32 `build/link7/gta_sa_nonmatching.symbols.txt` from LINK 7.0's map, and `modern.py --link`
`build/modern/gta_sa.symbols.txt` from lld-link's. Each is `address name` lines (a readable name after a tab where the
name is decorated) under a first comment line naming the exe, its base, whether it can move and its sha256:

```
# gta_sa_nonmatching.exe i386 PE, base 0x400000, fixed, sha256 33b67e5b...
0053bc80 ?Initialise@CGame@@SA_NPBD@Z	public: static bool __cdecl CGame::Initialise(char const *)
```

A mod made with NormalX32 or the clang exe reads its own exe's file, as the addresses move whenever code does: the
matching exes' and NormalX32's are `fixed` (loaded at 0x400000), the clang exe's `relocatable` (/DYNAMICBASE: at run
time `GetModuleHandleA(NULL) + (address - 0x400000)`). [README.md](../README.md#modding-the-symbols-file) has the
format, what's left out and an example of a mod resolving a name from it. If a link can't write its file, the build
says why and fails.

## A modern compiler (#3741)

For debugging and modding, the game and RenderWare also compile with a modern compiler. It never matches; `--link`
makes a running exe of it ([below](#the-link---link-4684)). `tools/modern.py` compiles every `.cpp` and `.c` of
`src/` with clang as a Windows x86 compiler, against the same headers the matching build gives cl (`src\`,
RenderWare's SDK headers, VC7's, the Platform SDK's and DirectX 9.0b's in `deps\`), never an installed Visual Studio's
or Windows SDK's:

```sh
python3 tools/modern.py                      # every file: build/modern/obj/*.obj and build/modern/report.tsv
python3 tools/modern.py src/Game/Core/Timer.cpp --verbose
python3 tools/modern.py --show FILE          # the command line, for an IDE or a script of your own
```

It takes any recent clang (clang 21 was used): `clang` on the `PATH`, `--clang PATH` or `GTASA_CLANG`. On Windows
that's LLVM's installer's `clang.exe`. It needs only Python 3, clang and `deps\`. Each file is reported as compiles
(no warnings), warnings or errors, with its counts and first error, in `build\modern\report.tsv`, in the
`file(line,col): error: ...` form an IDE's error list reads.

All 467 files compile (2026-11-23, clang 21.1.8): 365 without warnings, 102 with warnings. Before #3741's fixes, 385
compiled. The warnings are cl 13's text that modern compilers frown on but take: a string literal given to a `char *`
(54 files), switches that leave out enumerators (24), unused values (9), comparisons that are always true or false (8),
narrowing in braces (3), and a few of other kinds. What `modern.py` gives clang, and why:

| Flags | Why |
|---|---|
| `--target=i686-pc-windows-msvc -fms-extensions -fms-compatibility -fms-compatibility-version=19.40` | Microsoft's ABI, name decoration and extensions (`__asm` blocks included), with Visual Studio 2022's language rules |
| `-std=c++14` | MSVC 2022's default |
| `-funsigned-char`, `-include src/Game/precompiled.h` (game files only) | build.py's `/J` and the precompiled header's text, as a forced include |
| `-DNONMATCHING` | every file's drafts, as VS.NET 2002's NormalX32 does |
| `-DNOASM` | RenderWare's headers' own switch for `RwFastRealToUInt32Inline`, whose `__asm FLD DWord Ptr[x]` clang can't read: its C form instead |
| `-nostdlibinc`, then `-I src`, then `-isystem` for the rest in cl's order | deps/'s headers, not a Visual Studio clang would look for; deps/'s warnings aren't counted |
| `-fno-threadsafe-statics -fno-sized-deallocation -fno-exceptions` | so the objects need nothing VC7's LIBCMT lacks: `_Init_thread_header`, sized `operator delete`, `__CxxFrameHandler3`. The game throws and catches nothing, and VC7's STL leaves out its `try` blocks without `_CPPUNWIND` |
| `-fno-rtti` | cl 13's default, as build.py gives no `/GR`: no `??_R` type descriptors |
| `-Wno-error=c++11-narrowing` | narrowing in braces (skeleton.cpp's key tables of bytes, clouds.cpp's `RwRGBA`, garages.cpp's `case -2`) is a warning, as it is to MSVC 2022 (C4838, C4305): that text is what cl 13 compiles |
| `-fno-strict-return` (C++) | cl returns what's in `eax` from a non-void function that ends without a `return` (AEVorbisDecoder.cpp's `vorbisCloseCB`); clang would take the end as unreachable and trap there (`ud2`). The Linux port's switch too |
| `-fno-strict-aliasing` | the game reads one type through a pointer to another all over, which cl never took advantage of. The Linux port's switch too |
| `-ivfsoverlay build/modern/headers.yaml` (not on Windows) | header names matched without case, as on Windows: VC7's headers are `ASSERT.H` and the code says `<assert.h>`, its folders too (`<sys/types.h>` is `SYS\TYPES.H`) |
| `-g -gcodeview` (`--link` only) | CodeView debug information, for the PDB lld-link writes |
| `-O2 -fno-builtin-exp2` (`--link --opt` only, #4714) | the optimised exe; the optimiser would make `pow(2, x)` a call of C99's `exp2`, which VC7's LIBCMT hasn't got |

Two of deps/'s headers need a fix for clang: VC7's `XSTRING` casts to a dependent type with no `typename` in
`npos`'s initialiser, which modern compilers refuse; and VC7's x86 `va_start` in `STDARG.H` is the address of the last
named parameter plus its size, which clang's optimiser breaks once it inlines a variadic function (at `-O2` the
renderers' `port_snprintf` read the caller's stack as its arguments and faulted on OpenGL's and Vulkan's first shader,
#4714): the copy has clang's `__builtin_va_start`, `__builtin_va_arg` and `__builtin_va_end` (a `va_list` is a `char *`
to both). `modern.py` writes the fixed copies into `build\modern\include\`, ahead of VC7's, at each run
(`HEADER_FIXES`); deps/ itself is never changed.

**What was fixed in `src/`** (#3741), none of it changing a byte of the matching build (its gates are each PR's):
declarations modern C++ doesn't find (a function declared only as a `friend`, `nvc` in Entity.cpp and
`RpAnimBlendClumpGetAssociation` in TaskAnims.cpp and PedFight.cpp, which now include RpAnimBlend.h), C calls with no
prototype (clang 16 and later refuse an implicit declaration: `<string.h>` in batextur.c and baworld.c, baworobj.h in
baworld.c, `_rwD3D9RenderStateVertexAlphaEnable` in three RenderWare files), a definition whose type differs from the
SDK header's (`RwImageStreamGetSize`, `RwInt32` as rwcore.h and Android have it), and an include whose case differs from
the file's (ModelInfo.cpp's `2DEffect.h`). One `__asm` needed a guard: osw.cpp's `CheckCodeSum` takes `offset
startLabel`, which clang leaves an undefined `__MSASMLABEL_` symbol, so under `#if defined(__clang__)` it's `lea eax,
startLabel`, the same address; cl 13 compiles the `#else`, its text unchanged. The other `__asm` blocks of `src/`
compile as they are.

### With clang-cl or MSVC 2022 on Windows

`modern.py` runs clang's own driver. For an IDE's own compile, the same thing with `clang-cl` is, from the
repository's root (all 467 files compile with it, tried on Linux with clang 21's clang-cl and the overlay added):

```bat
clang-cl --target=i686-pc-windows-msvc /c /nologo /std:c++14 /J /FIsrc\Game\precompiled.h /DNONMATCHING /DNOASM ^
  /X /GR- /Zc:threadSafeInit- /Zc:sizedDealloc- -Wno-nonportable-include-path -Wno-error=c++11-narrowing ^
  /Isrc /external:Ideps\rw36\RW36\Graphics\rwsdk\include\d3d9 /external:Ibuild\modern\include ^
  /external:Ideps\vc7\INCLUDE /external:Ideps\vc7\PLATFORMSDK\Include /external:Ideps\dx90bsdk\sdk\Include ^
  /FoFile.obj src\Game\...\File.cpp
```

The game's `.c` files without `/FI` and `/std:c++14`, RenderWare's without `/J` either. Run `modern.py` once first,
for `build\modern\include\`. `/external:I`, not `/imsvc`: deps/'s headers have to come ahead of clang's own
`stddef.h` and the others, as they do for cl (with `/imsvc`, MemoryMgr.cpp and Vehicle.cpp lose VC7's `uintptr_t`).
clang-cl's exceptions are off unless `/EHsc` is given, which is what's wanted here. MSVC 2022's `cl` takes the same
switches without the two `-W` ones (`/external:I` is its own); that hasn't been tried (no MSVC here), and VC7's
headers may need more of `HEADER_FIXES` for it.

### The link: `--link` (#4684)

`python3 tools/modern.py --link` compiles every file and links them with LLVM's `lld-link` into
`build\modern\gta_sa.exe`: a non-matching game for 32-bit Windows, built by clang, that runs with PC's own D3D9
renderer, DirectSound and DirectInput (tried under wine into a game, 2026-12-01). `--link --fixes` defines `GTA_FIXES`
too, into `build\modern-fixes\`. `--link --opt` compiles at clang's `-O2` (the default is `-O0`, for a debugger) into
`build\modern-opt\` (`build\modern-opt-fixes\` with `--fixes`; #4714: played into the world on D3D9, OpenGL and Vulkan). It
needs `tools/build.py` run once first (the reference link's map gives the objects' order and the names `config/aliases/` joins; its `rc.exe` gives the resources, `build\rsrc-nonmatching\gta_sa.res` with NONMATCHING defined: the device selection
dialog with the renderer's list, #4686). `lld-link` is the devenv's,
or LLVM's Windows installer's `lld-link.exe`, or `--lld-link PATH` / `GTASA_LLD_LINK`. `tools/modernlink.py` has the
details:

- **Objects.** link7.py --nonmatching's list in its order, with clang's objects of `src/` in cl's place. ML still
  assembles `src/`'s three `.asm` files (RenderWare's x86 maths) and what's left in `asm/` (HASP4), as clang can't
  read MASM. libjpeg 6b, libpng 1.0.12 and zlib 1.1.3 are compiled by clang from `thirdparty/` (their original
  releases, #2745, with `thirdparty/patches/` applied as `libsource.py` applies them), the members the reference link
  linked.
- **The C runtime is VC7's** `LIBCMT.LIB` and `LIBCPMT.LIB` (with `OLDNAMES.LIB`), as in the cl 13 link: everything
  clang's objects take from a runtime is there, given `modern.py`'s C++ flags (no thread-safe statics, no sized
  delete, no exceptions or RTTI), and `src/` is written against VC7's headers. A modern CRT (the UCRT and MSVC's STL)
  would need every file compiled against its headers instead, which only the x64 build tries (#4473, #4559), and a
  download this build doesn't need. `wincrt0.obj` is taken out of LIBCMT and given first, as lld-link would otherwise
  take `crt0.obj` for `__amsg_exit` before it looks for the entry point.
- **Libraries.** The Platform SDK's, DirectX 9's, Ogg Vorbis's and EAX's import libraries of `imports.LIBRARIES`,
  `d3dx9.lib`, `dinput8.lib`, QuickTime's, the GUID libraries, and VC7's `DELAYIMP.LIB` for `/DELAYLOAD` of d3d9,
  DINPUT8, DSOUND and DDRAW, all from `deps\`. lld-link writes the import tables itself, as LINK does.
- **Names.** The nine names only `config/aliases/` joins (a function declared under another class or type, the HASP4
  code's undecorated KERNEL32 names) are given as `/ALTERNATENAME`, found as link7.py finds its weak externals.
- **Flags.** link7.py's, without the original's layout: no `/FIXED` or `/FILEALIGN`, so the image can be relocated;
  `/DEBUG` with `build\modern\gta_sa.pdb` from clang's CodeView (`-g -gcodeview`), for a native debugger;
  `/SAFESEH:NO`, as ML's and VC7's objects have no safe-handler tables. The code is clang's `-O0`.

lld-link's `link.log` has about 1,900 warnings, all about the old CodeView in VC7's and VC6's objects (`unrecognized
magic`, `empty symbols subsection`, LIBCMT's PDB missing): their debug information is left out of the PDB.

#### The renderers: D3D9, OpenGL and Vulkan (#4688, #4724)

The exe has three renderers, chosen in the device selection dialog's "Renderer" list on every start: PC's Direct3D 9
(RenderWare's D3D9 driver), **OpenGL**, the Linux port's RWMBR driver (`port/linux/renderer`) with its GL ES 2
render queue on a desktop GL context, and **Vulkan**, the same driver with its Vulkan render queue (`rq/vulkan`).
`tools/modernrender.py` builds the other two and has the details:

- RWMBR's units are compiled by clang as the Linux port compiles them, with `port/windows/renderer`'s Win32 layer: the
  WGL context on the game's own window (no SDL), Win32 threads for the render queue, D3D9's list of video modes (made
  as RenderWare's D3D9 driver makes it, so that `gta_sa.set`'s index of the resolution is the same mode for every
  renderer and exe, #4767), with full-screen ones as D3D9 has them (#4725, #4768: the display's mode is changed, at
  `GetRefreshRate`'s rate, and the desktop's comes back when the game loses the focus and at its end; the desktop's own
  size, a failed change or `GTASA_PORT_BORDERLESS=1` is a window without borders over the monitor), and an
  `IDirect3DDevice9` with the gamma ramp and caps `osw.cpp` asks for. `psGrabScreen` (the gallery's photos,
  `RwGrabScreen`) takes the camera raster's pixels, which RWMBR's camera lock reads back from the last frame drawn
  (#4769). Windows has no GL ES: the context is OpenGL 4.1 or later, which reads the GL ES 2
  shaders (`#version 100`); `gl_win32.cpp`, written from `GLES2/gl2.h` at each build, looks every GL ES function up
  in the context, so nothing of `opengl32.dll` is imported and a D3D9 start never loads it.
- Both drivers define the same names (`_rwDeviceGetHandle`, the D3D9 entry points the game calls, the plugins'
  pipelines, the game's custom pipelines...). Each set's copies are renamed by `llvm-objcopy` (`d3d9_`, `mbr_`), and
  the shared names (146 functions) jump through a table the selection fills (`build\modern\render\render_sets.s`).
  `osw.cpp` (NONMATCHING) selects the saved renderer before RenderWare starts, as a driver registers its plugins in
  `RwEngineInit`; choosing another one in the dialog saves it and starts the game again with it, in the mode chosen.
- It needs the GL ES headers (`GLES2/gl2.h`, `EGL/egl.h`, `KHR/khrplatform.h`), the Khronos registry's committed in
  `thirdparty/khronos` (`GTASA_RENDER_INCLUDE` names others ahead of them, then the devenv's profile or pkg-config's
  `glesv2` are looked in), and `llvm-objcopy`. `GTASA_PORT_LOG=<file>` writes the
  renderers' traces there (`GTASA_PORT_TRACE=1` for more), as a Windows program's stderr goes nowhere.
- Vulkan is a second render queue backend in RWMBR's set (prefixed `vk_`), on a `VK_KHR_win32_surface` surface on the
  game's window. Nothing of `vulkan-1.dll` is imported (`vk_win32.cpp`, written at each build, looks each function up
  in the loader), so a machine without Vulkan only loses that choice: it falls back to D3D9 with a message. Windows has
  no shaderc: `tools/vkspirv.py` compiles the shaders' SPIR-V on the build's host with glslc (shaderc's: the devenv
  and `nix-shell nix/linux-port-shell.nix` have it, or `GTASA_GLSLC`) for every shader flag set
  `port/windows/renderer/vulkan-shaders.txt` lists (sets recorded from the Linux port, widened over the fog, the alpha
  test and the number of lights), into a table the backend looks its shaders up in. A set that isn't there is said in
  the log (`GTASA_PORT_LOG`) and its draws are skipped; `vkspirv.py --merge` adds the cache folder's
  `vulkan\missing-shaders.txt` to the list. It needs the Vulkan headers (`vulkan/vulkan.h`: Vulkan-Headers 1.4.357's,
  committed in `thirdparty/vulkan-headers-1.4.357`, or `GTASA_RENDER_INCLUDE`'s), glslc (or a table made elsewhere,
  `GTASA_VULKAN_SPIRV_TABLE`) and a C++ compiler for the host; without them the exe has D3D9 and OpenGL only.

#### On Windows, with LLVM's installer (#4713)

`modern.py --link` (and `--opt`) runs on Windows with no Visual Studio and no Windows SDK: the headers and libraries
are `deps\`'s (VC7's, its Platform SDK's, DirectX 9's), the C runtime is VC7's LIBCMT, and `deps\`'s ML and RC run
natively. Windows matches header names without case itself, so there's no VFS overlay. It needs:

- **Python for Windows** and **`deps\`**, as the other configurations do, and **a matching build once** (`py -3
  tools\build.py`, or the Compact configuration), whose map gives the objects' order and whose `build\rsrc\gta_sa.res`
  the resources. Until `build.py` links with LINK 7.0, that build needs MSYS2's GNU ld
  ([what it needs](#what-it-needs)), and it always needs `capstone` (`py -3 -m pip install capstone`), which it
  checks for before it starts.
- **LLVM**, from llvm.org's Windows installer (any recent version; clang 21 is what's used on Linux, 23.1.7 was tried
  on Windows): `LLVM-<version>-win64.exe` up to LLVM 22, `LLVM-<version>-win64.msi` from LLVM 23. It has
  `clang.exe`, `lld-link.exe` and `llvm-objcopy.exe`. They're taken from the `PATH`, else from the installer's
  folder: the one the `.exe`'s registry key `HKLM\SOFTWARE\LLVM\LLVM` names, the `.msi`'s install location (it
  writes no key of its own: its entry in Windows' installed programs, which an install into a folder of your own,
  `msiexec /i LLVM-23.1.7-win64.msi INSTALL_ROOT=D:\llvm\`, keeps), or `%ProgramFiles%\LLVM\bin`, both installers'
  default. So the `.exe`'s "add LLVM to the PATH" isn't needed (the `.msi` doesn't offer it). `GTASA_CLANG`,
  `GTASA_LLD_LINK` and `GTASA_LLVM_OBJCOPY` name others. Neither installer has `llvm-undname`, so the exe's
  `gta_sa.symbols.txt` has no readable third column on Windows (`llvm-cxxfilt` reads no MSVC names).
- **For OpenGL**, nothing more: the Khronos headers it compiles against (`GLES2\gl2.h`, `gl2platform.h` and
  `gl2ext.h`, `EGL\egl.h` and `eglplatform.h`, `KHR\khrplatform.h`), which neither LLVM nor the Vulkan SDK has, are
  the Khronos registries' committed in `thirdparty\khronos` (pinned commits in its `VENDOR.md`).
  `GTASA_RENDER_INCLUDE` (folders separated by `;`) names other headers to take ahead of them.
- **For Vulkan**, its headers are Vulkan-Headers 1.4.357's, committed in `thirdparty\vulkan-headers-1.4.357`; the
  shaders' SPIR-V wants glslc, LunarG's Vulkan SDK's: its installer sets `VULKAN_SDK`, whose `Bin` has `glslc.exe`
  (found there when it isn't on the `PATH`). `vkspirv.py`'s host program, which writes the
  shaders' sources for glslc, is built as the exe's own code is, by clang against VC7's headers and LIBCMT and linked
  by lld-link, so it needs nothing more. The SDK's installer also puts its `Bin` first on the system `PATH`, sets
  `VK_SDK_PATH`, registers its layers under `HKLM\SOFTWARE\Khronos\Vulkan\ExplicitLayers` and updates the Vulkan
  loader in `System32` (`VulkanRT`); of those the build only uses `VULKAN_SDK`, so taking its `Bin` off the `PATH`
  again changes nothing here. Without glslc, `GTASA_VULKAN_SPIRV_TABLE` can name a table made on another
  machine from the same commit (`python3 tools/vkspirv.py --out vk_spirv_table.cpp` there): it's taken once every
  shader of this tree is in it, and refused as another revision's otherwise, so a machine without the SDK
  still gets Vulkan that way. Without glslc or a table the exe has D3D9 and OpenGL only.

```bat
py -3 tools\build.py
py -3 tools\modern.py --link             & rem build\modern\gta_sa.exe, -O0, and its PDB
py -3 tools\modern.py --link --opt       & rem build\modern-opt\gta_sa.exe, -O2
```

In Visual Studio, pick the **Modern** or **ModernOpt** configuration of `ide\vs2025\gtasa.sln` (or `vs2010`'s,
`vs2005`'s) and Build; Debug starts the exe in `deps\game` with its PDB. Visual Studio passes its own environment
on, so set any of the variables above (`GTASA_VULKAN_SPIRV_TABLE`, `GTASA_RENDER_INCLUDE`...) before starting it. The first lines `modern.py` prints say
which renderers the exe got and why one is missing.

### For x86-64: `--x64` (#4421)

`python3 tools/modern.py --x64` compiles the same files for 64-bit Windows (`--target=x86_64-pc-windows-msvc`) into
`build\modern-x64\`, as a port build: it defines `GTA_PORT`, the switch `src/` uses for what the ports change and no
matching build defines. It turns on clang's 64-bit warnings (a pointer cast to or from a narrower integer, a 64-bit
value stored in a 32-bit one) and writes every file's diagnostics to `build\modern-x64\diagnostics.txt`, which is
the x64 port's inventory of what isn't 64-bit clean (#4421 has it by class and unit).

It compiles against a modern C runtime's headers (#4473). VC7's `LIBCMT.LIB` has no x64 build, so a 64-bit link takes
a modern CRT, and VC7's headers fall short for x64 anyway: they know `_WIN64`, but `SETJMP.H` has no x64 `jmp_buf`,
which rtpng.c's `png_struct` starts with. The CRT's include folders come ahead of VC7's:

```sh
python3 tools/modern.py --x64                    # wine's msvcrt headers, next to the wine on the PATH (the devenv's)
python3 tools/modern.py --x64 --crt none         # VC7's only: rtpng.c doesn't compile
```

```bat
rem Visual Studio 2022's: its include folder (the C++ library and vcruntime) and the Windows SDK's ucrt
python tools\modern.py --x64 --crt "%VCToolsInstallDir%include" --crt "%UniversalCRTSdkDir%Include\%UCRTVersion%\ucrt"
```

`GTASA_CRT` gives the same folders as `--crt`, separated by `;` on Windows and `:` elsewhere. Without either, `modern.py`
takes wine's: `include/wine/msvcrt` beside the `wine` on the `PATH` (the devenv has it), a UCRT-style CRT of C headers,
with `include/wine/windows` after deps/'s headers for the `<sal.h>` they include. A CRT with no C++ library in its
folders (no `<new>`, as wine's) is given to the `.c` files only: VC7's C++ library is written for VC7's CRT headers
(its `<cwchar>` and `<cmath>` want `fwide`, `mbsinit` and the `long double` functions, which wine's don't declare), so
the `.cpp` files keep VC7's. With Visual Studio 2022's folders (its include has the C++ library) every file gets them.
The first line `modern.py` prints says which it took. Only wine's has been tried (no Visual Studio here): with it every
file compiles, rtpng.c included, and the other files' diagnostics are the same as with VC7's headers.

A 64-bit link (not tried: no `lld-link` here) needs the same CRT's libraries: Visual Studio 2022's x64 `vcruntime`,
`ucrt` and `libcmt`/`msvcrt` with the Windows SDK's import libraries; or, for wine's headers, wine's own x64 import
libraries (`lib/wine/x86_64-windows/libucrtbase.a`, `libvcruntime140.a`, `libkernel32.a`, `libd3d9.a`,
`libdinput8.a`, `libdsound.a`, ...), which lld-link should read (untried), though wine has no C++ library or CRT start-up to link
with them. The game's `.cpp` files then have to be compiled against that CRT too (VC7's `stdio.h` reaches into
`_iob`, which the UCRT doesn't have), so a full link needs a CRT with its C++ library: Visual Studio 2022's (or
`xwin`'s copy of it). libpng and zlib come from their original releases in `thirdparty/` (#2745), compiled against the
same CRT, as port/linux/CMakeLists.txt does: rtpng.c's `png_struct` is libpng 1.0.12's start of it, `jmp_buf` first,
so both have to see the same `jmp_buf`.

A port build has no assembly (#4472): x64 takes no `__asm`, and nothing assembles MASM. Under `GTA_PORT`, cpuext.c's
and osw.cpp's cpuid and rdtsc, and d3d9device.c's MXCSR, are compiler intrinsics
(`src/RenderWare/driver/common/portcpu.h`: MSVC's `<intrin.h>`, or gcc's and clang's `<cpuid.h>` and builtins);
d3d9device.c gives RenderWare its own C matrix and vector multiplies (bamatrix.c, bavector.c) in place of the three
`.asm` files and ssematml.c, skin2's D3D9 node blends with skind3d9generic.c's C in place of ssematbl.c, and the x87
precision control and osw.cpp's code-range check are left out. ssematml.c, ssematbl.c and x86matbl.c's
`_rpSkinIntelx86MatrixBlend` compile to nothing there. `--x64` also defines `RWINT32FROMFLOAT`, the SDK's switch for
rwplcore.h's `int32fromreal` (an x87 `fistp`): its C cast instead.

## What it needs

- **Python 3** (3.8 or later). `ide.cmd` runs it with `GTASA_PYTHON` if that's set (a full path to `python.exe`),
  else the `py` launcher, else `python` from the `PATH`. Microsoft Store's `python` stub doesn't count. Compact and
  NormalMatching need `capstone` for the SecuROM pass: `py -3 -m pip install capstone`.
- **`deps\`**, one of the three ways in the README's [Getting started](../README.md#getting-started): the prepared
  zip unzipped in the repository's root, `tools\fetch-deps.py` and `tools/extract-deps.sh`, or your own copies. A
  piece that's missing is a `GTASA0006` error naming it. No game files are needed to build.
- **LLVM** for Modern and ModernOpt only: llvm.org's Windows installer, found in its own folder
  ([on Windows](#on-windows-with-llvms-installer-4713)), and for their Vulkan renderer the Vulkan SDK's glslc (the
  Khronos headers are committed in `thirdparty/`). A missing clang or lld-link is a `GTASA0009` error.
- **GNU ld**, `i686-w64-mingw32-ld`, until build.py links with LINK 7.0 (`LINK7_BY_DEFAULT`, above): Compact and
  NormalMatching link with it. MSYS2's `pacman -S mingw-w64-cross-mingw32-binutils` puts it in
  `C:\msys64\opt\bin`. `ide.py` finds it there by itself (with `C:\msys64\usr\bin` for its `msys-2.0.dll`), or
  anywhere on the `PATH`. NormalX32 (LINK 7.0's link) and VS.NET 2002's links don't ask for it, and nothing does after
  the switch. Without it, set **`GTASA_LINK7=1`** before starting Visual Studio: Compact and NormalMatching are then
  `build.py --link7`, LINK 7.0's link, which ends in `doesn't match` (an error per function out of place, #3750) until
  the switch, but writes the map and resources NormalX32, Modern and ModernOpt need, so a machine with no MSYS2 builds
  those (#4713, tried on Windows 11).
- **Visual Studio 2017 or later** (vs2025): the "Desktop development with C++" workload **with its MSVC build tools**
  (the workload's default). The projects compile nothing with them, but a Makefile project still loads the toolset's
  props: with the workload's required components alone (no MSVC), every configuration stops at `MSB4019: ...
  Microsoft.VCToolsVersion.VC.14.52.props` not found. No Windows SDK is needed.

Of `tools/`, the projects run only the build's tools, the first group of [tools/README.md](../tools/README.md).
Nothing else: no compiler is installed, and the project files have no paths of anyone's machine in them.

## Keeping them current

The projects list every file of `src/` that git tracks, in filters by folder, to browse and search them. They're
written by `tools/gen-ide.py`, so after adding, removing or renaming a file of `src/` run

```sh
python3 tools/gen-ide.py          # writes ide/
python3 tools/gen-ide.py --check  # exits 1 if ide/ isn't what it would write
```

and commit what changed: VS.NET 2002's NormalX32 link stops at a file of src/ its projects didn't compile. The
output only depends on the file list and build.py's `LINK7_BY_DEFAULT` (the GUIDs come from fixed names), and it's
CRLF, as Visual Studio writes it (`.gitattributes` keeps it as it is). Don't edit the project files by hand: change
`tools/gen-ide.py` instead. Settings you change in the IDE that it keeps in the project file go when it's next
written; the ones in `.user`/`.suo` files stay.

## Not tried yet

These projects were written and checked on Linux (#3740's journal entry has how): the files are well-formed XML in
their formats, `ide.cmd`'s branches ran under wine's `cmd.exe` from a path with spaces and brackets, and the
commands it runs built both configurations.

Modern and ModernOpt (#4713) were checked on Linux too: `ide.py build`, `rebuild` and `clean` of both built and
removed `build\modern` and `build\modern-opt`, `ide.cmd` under wine's `cmd.exe` passed `build Modern` on, the
response file's quoted paths were read by lld-link with both its Windows and its POSIX quoting from a folder with
spaces and brackets, LLVM's installer's folder was found as `vc7.llvm_tool` looks for it, and `vkspirv.py`'s host
program built against VC7 (run under wine) wrote the same table as a native one.

On Windows (2026-12-02, #4713, a Windows 11 laptop with a GTX 1050 and an HD 630, no Visual Studio and no Windows
SDK): LLVM 23.1.7's `.msi` and the Vulkan SDK 1.4.363.1 installed silently into folders of their own, with nothing
of either on the `PATH`, and Python 3.10. `modern.py --link` and `--link --opt`, and `ide.cmd build ModernOpt`, built
the exe with D3D9, OpenGL (`thirdparty\khronos`, no `GTASA_RENDER_INCLUDE`) and Vulkan from the repository's folder
and from one with spaces and parentheses in its path (`C:\...\with space (x)\repo`); clang, lld-link and llvm-objcopy
were found in the `.msi`'s folder, glslc in `%VULKAN_SDK%\Bin`, and `vkspirv.py`'s `spirv-sources.exe` ran natively.
That took four fixes, none of them reached on Linux: the `.msi`'s folder (above), C's incompatible pointer types,
an error from clang 23 (`modern.py`'s `C_FLAGS`), clang 23's vector deleting destructors (weak externals, renamed with
their backend set by `modernrender.py`), and VC7's `LIBCMT.PDB` beside `LIBCMT.LIB` (`modernlink.py`). The exe
(`-O2`, with `port/linux/tools/scene-hook.patch` to drive it) reached the main menu and the world on all three
renderers, on the GTX 1050 and on the HD 630, chosen by the registry's `Renderer` value. Not tried on Windows yet: `build.py` itself (the matching build came from Linux:
`capstone` wasn't installed), Visual Studio (the error list, the debugger with lld-link's PDB), and the `.exe`
installer of LLVM 22 and before.

`tools\build.py` (Compact and NormalMatching's command) was tried on Windows 11 (#4713, win3's journal entry of
2026-12-02), with python.org's Python 3.10 and `capstone` 5.0.9 from PyPI in a venv, no MSYS2 and no wine: with
`--link7`, as GNU ld wasn't installed, it compiled, assembled and linked natively in about 90 s, and both exes, and
`--nonmatching --link7`'s, were the Linux `--link7` build's bytes (LINK's matching link doesn't match yet, on either
side), from a CRLF checkout in a folder with a space and brackets too. What hasn't been tried there: the default link
with MSYS2's GNU ld, so a matching exe and the gates that read one (`try-func.py`, `check-relocation.py`,
`count-windows.py`, which also need `pefile`, and `link7.py --check`, which needs the matching build).

**Tried on Windows 11** (#4713, win4, journal 2026-12-02): Visual Studio Community 2026 (18.12) with the "Desktop
development with C++" workload and its MSVC build tools, no MSYS2, `GTASA_PYTHON` naming a venv with `capstone` and
`pefile`, LLVM 23's installer and the Vulkan SDK:

| | vs2025 (`msbuild`, `devenv /build`) | vs2010 (in VS 2026) |
|---|---|---|
| **Compact**, **NormalMatching** | with no GNU ld: `GTASA0007`; with `GTASA_LINK7=1`: LINK 7.0's link, `doesn't match` (#3750) as an error per function, double-click to its file | not tried |
| **NormalX32** | built, after a matching build's map or `GTASA_LINK7=1`'s | built |
| **Modern**, **ModernOpt** | built (with #4830's clang 23 fixes) | Modern built |
| **Clean** | each configuration's | not tried |

- The error list: cl's `file(line): error C2065` and clang's `file(line,col): error : ...` (a deliberate error in a
  scratch copy) are MSBuild errors on the file and line; `GTASA0001`/`GTASA0002`/`GTASA0007`/`GTASA0009` too.
- **F5** in Modern (Visual Studio 2026 by automation, in the user's session): Visual Studio built the project, started
  `build\modern\gta_sa.exe` in `deps\game` and stopped at a breakpoint on WinMain's first statement in `osw.cpp`,
  with lld-link's PDB's source, call stack and locals. Without the game's folder as the working directory the exe
  doesn't start (`vorbisfile.dll` not found).
- The user's Visual Studio 2022 (17.11) `msbuild` built vs2025's NormalX32 too.

Not tried: vs2005's `.vcproj` (Visual Studio 2026 doesn't load it: VS 2005 or 2008, or an upgrade, are needed, and
neither is downloadable from Microsoft without a subscription), VS 2010 itself, VS.NET 2002's native solution, and
Compact or NormalMatching ending in `matches` on Windows (GNU ld, until #3736).
