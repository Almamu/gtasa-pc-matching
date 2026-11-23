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

| Configuration | Build runs | Gives (what the debugger starts) |
|---|---|---|
| **Matching** | `tools/build.py` | `build\gta_sa.exe`, and `build\gta_sa_original.exe`. Ends in `matches`, or an error for each function that differs, on its source file |
| **NonMatching** | `tools/build.py --nonmatching`, then `tools/link7.py --nonmatching` | `build\link7\gta_sa_nonmatching.exe`: everything in `src/`, drafts included, linked by VS.NET 2002's LINK 7.0 with nothing at a fixed place, so code can grow, shrink or change. Nothing is compared, and it isn't tested at run time |

NonMatching takes the objects' order from the Matching build's map, so build **Matching once first** in a fresh
checkout (it says so if you haven't).

All of it is `ide\ide.cmd <build|rebuild|clean> <Matching|NonMatching>`, which runs `tools\ide.py`. That works from
any `cmd.exe` too.

- **Errors.** cl's, ML's and LINK's messages are passed through whole (`GTASA_FULL_OUTPUT`), and they're already in the
  `file(line) : error C2065: ...` form the error list reads. What the build itself reports is put in that form:
  `GTASA0001` an executable that doesn't match, `GTASA0002` a function whose bytes differ (double-click goes to its
  file), `GTASA0003` ld's errors, `GTASA0004` any other failure, `GTASA0005`-`0008` a missing prerequisite.
- **Clean** removes what the configuration's build wrote (executables, maps, objects, LINK's output), but not the
  compile cache in `build\compiled`, which is keyed by content and can't be stale, so **Rebuild** only recompiles what
  changed. Delete `build\` for a build from nothing. Matching's Clean also removes `build\obj`, which NonMatching
  needs, so build Matching again after it.
- **Debugging** starts the configuration's exe with `deps\game` as its working directory (VS2010 and later; in
  VS2005 and VS.NET 2002 set it in the project's Debugging properties). There are no symbols, only the maps (`build\obj\*.map`,
  `build\link7\gta_sa_nonmatching.map`).
- **IntelliSense** gets `src\`, the SDKs' headers in `deps\` and `src\Game\precompiled.h` as a forced include, with
  `NONMATCHING` defined in NonMatching.

## VS.NET 2002: `vs2002/` (#3739)

The native solution: VS.NET 2002 compiles the game itself, with its own cl 13.00.9466, as the original was built.
It assumes VS.NET 2002 is installed. Open `vs2002\gtasa.sln`. Its three projects:

| Project | Type | NonMatching | Matching |
|---|---|---|---|
| `game` | Static library (`ConfigurationType="4"`) | Every game file of `src\Game\`, compiled by VS.NET 2002's cl with build.py's flags (`/O2 /Gy /GX /MT /J`, `/DNONMATCHING`), and the precompiled header as build.py makes it: `precompiled.cpp` (and `precompiled_c.c` for the C files) are `/Yc` with no name, through their `#pragma hdrstop` right after the forced include `Game/precompiled.h` (as build.py's `PCH_UNIT`), every other file `/FI` and `/Yu` of it. `/X` and the include path give cl `deps\`'s headers in build.py's order, not the installed Visual Studio's directories | Not built |
| `renderware` | Utility (`ConfigurationType="10"`) | Every `.c` of `src\RenderWare\` compiled by VC6 SP5's cl from `deps\vc6`, a custom build step per file with build.py's flags (`/O2 /Gy /GX /MT /G5 /Ob2`). VS.NET 2002 can't use another compiler as its own, and a custom build step keeps a file's own compile, its errors and its rebuild-when-changed in the IDE, which a Makefile project wouldn't | Not built |
| `gtasa` | Makefile (`ConfigurationType="0"`) | Links: `ide.cmd build NonMatching --compiled build\ide\vs2002\NonMatching`, which is `link7.py --nonmatching --compiled ...`: LINK 7.0 links the two projects' objects (in the matching build's object order, with asm/'s, the resources, RenderWare's archives and the import libraries) into `build\link7\gta_sa_nonmatching.exe` | **Temporary**: `ide.cmd build Matching`, the matching build (`tools/build.py`, GNU ld), as the NMake projects do, until LINK 7.0 links the matching exe (#3736) |

The link isn't VS.NET 2002's own linker step: what LINK is given (the objects in the original's order, asm/'s objects,
the weak externals of `config/aliases/`, RenderWare's archives, the import libraries made from `config/imports/`) is
worked out by link7.py from the matching build, so it stays a script until Phase 2 makes those inputs build products.

NonMatching defines `NONMATCHING` in every file, where build.py --nonmatching defines it only in files with something
not matching: the project doesn't change as functions get matched. Only two headers test it (Camera.h, d3d9raster.h),
and neither changes a layout. Played under wine with the flags the projects give, 462 of the 467 objects are
link7.py --nonmatching's own but for the paths cl writes in them and its label numbers; the other 5 (Camera.cpp,
Stats.cpp, Events.cpp, PedGroup.cpp, d3d9convrt.c) are count-fragile files whose functions all match, which build.py
compiles without `NONMATCHING`: Camera.h's and d3d9raster.h's extra declarations move their
symbol numbers. That's still a non-matching build that links.

Build **Matching once first**, as for the NMake projects: link7.py takes the objects' order from its map. The
NonMatching link itself needs no GNU ld; the Matching build still does.

What's left for the maintainer on Windows, as none of it could be tried here (VS.NET 2002 is in `deps\vsnet2002` only
as its installer, and nothing was installed): loading the solution and the three projects in VS.NET 2002; whether
`ConfigurationType="4"` is a static library and `"10"` a Utility project in 7.00 (the samples confirm 0, 1, 2 and 10,
the wizards name typeStaticLibrary; 4 is VCProjectEngine's value for it); the /Yc units being built before the
files that use them; the custom build steps running from the project's folder; and the IDE's command lines being the
ones the journal entry (2026-11-23, vs02) played under wine.

## The post-build step

What no linker gives the game's exe is `tools/postlink.py`, which runs on any linked exe and its map, ld's or LINK
7.0's (#3737). `build.py` runs it on each of its links, and VS.NET 2002's Matching configuration will call it as its
post-build step once LINK 7.0 links the matching exe (#3736):

```bat
python tools\postlink.py <LINK's exe> <its /MAP> build\gta_sa_original.exe --objects <the game's object folder>
python tools\postlink.py <LINK's exe> <its /MAP> build\gta_sa.exe --patched --objects <the game's object folder>
```

One link gives both exes. The first is the compact exe, held to `config/gta_sa.sha256`; the second, with
`--patched`, is the patched one, held to `config/gta_sa_patched.sha256`. Each step exits 1 if its exe isn't that, so
the IDE reports a failed build. In order, it runs:

| Pass | Tool | What it does | Needs |
|---|---|---|---|
| iat | `tools/iat.py` | writes the dump's IAT (asm/imports' values) over the linker's, after checking that each slot is the same import | the linker's IAT with the original's imports in the original's order |
| securom | `tools/securom.py` | SecuROM's re-encoding of the dual and equivalent functions (with `--patched`, only those `config/dual-patch.csv` has no bytes for) | each function's address from the map; for LINK's map, the size of its code from its object, which is why it takes `--objects` |
| header | `tools/fix-pe-header.py` | the game's headers, `config/pe-header.bin` | the original's section layout; it warns if the link's is different |
| truncate | `postlink.py` | ends the file where those headers say it ends, dropping the uninitialised data ld writes | nothing |

A library member's object is found by its member name (`game:File.obj` is `File.obj` in the folder). Both of
build.py's naming (`src_Game_..._File.obj`) and an IDE's (`File.obj`) work. `--keep-going` skips a pass that refuses
the link and runs the rest, for measuring a link that doesn't match yet. Today's LINK 7.0 output
(`tools/link7.py`) is like that, as ROADMAP.md's Phase 2 says.

## What it needs

- **Python 3** (3.8 or later). `ide.cmd` runs it with `GTASA_PYTHON` if that's set (a full path to `python.exe`),
  else the `py` launcher, else `python` from the `PATH`. Microsoft Store's `python` stub doesn't count. Matching needs
  `capstone` for the SecuROM pass: `py -3 -m pip install capstone`.
- **`deps\`**, the zip from `tools/package-deps.py` unzipped in the repository's root. No game files are needed to
  build.
- **GNU ld**, `i686-w64-mingw32-ld`, which both configurations still link with until Phase 2's LINK 7.0 build replaces
  it: MSYS2's `pacman -S mingw-w64-cross-mingw32-binutils`, which puts it in `C:\msys64\opt\bin`. `ide.py` finds it
  there by itself (with `C:\msys64\usr\bin` for its `msys-2.0.dll`), or anywhere on the `PATH`.

Of `tools/`, the projects run only the build's tools, the first group of [tools/README.md](../tools/README.md).
Nothing else: no compiler is installed, and the project files have no paths of anyone's machine in them.

## Keeping them current

The projects list every file of `src/` that git tracks, in filters by folder, to browse and search them. They're
written by `tools/gen-ide.py`, so after adding, removing or renaming a file of `src/` run

```sh
python3 tools/gen-ide.py          # writes ide/
python3 tools/gen-ide.py --check  # exits 1 if ide/ isn't what it would write
```

and commit what changed: VS.NET 2002's NonMatching link stops at a file of src/ its projects didn't compile. The
output only depends on the file list (the GUIDs come from fixed names), and it's CRLF, as Visual Studio writes it (`.gitattributes` keeps it as it is). Don't edit the project files by hand: change
`tools/gen-ide.py` instead. Settings you change in the IDE that it keeps in the project file go when it's next
written; the ones in `.user`/`.suo` files stay.

## Not tried yet

These projects were written and checked on Linux (#3740's journal entry has how): the files are well-formed XML in
their formats, `ide.cmd`'s branches ran under wine's `cmd.exe` from a path with spaces and brackets, and the
commands it runs built both configurations. Opening them in each Visual Studio, the error list and the debugger haven't
been tried on Windows yet.
