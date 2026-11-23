# IDE projects

Visual Studio projects for building the game from the IDE (ROADMAP.md, Phase 3; #3740). They're NMake (Makefile)
projects: Visual Studio doesn't compile anything itself. Build, Rebuild and Clean run the repository's build with the
compilers in `deps/` (cl 13 for the game, VC6 SP5 for RenderWare, ML 7), so no old Visual Studio has to be installed,
and its errors show in the IDE's error list.

| Folder | Open | For |
|---|---|---|
| `vs2005/` | `gtasa.sln` (`gtasa.vcproj`) | Visual Studio 2005 (and 2008, which converts it) |
| `vs2010/` | `gtasa.sln` (`gtasa.vcxproj`) | Visual Studio 2010 |
| `vs2025/` | `gtasa.sln` (`gtasa.vcxproj`) | Visual Studio 2012 and later: 2017, 2019, 2022, 2026. It takes whatever toolset the installed one has, as an NMake project uses none of it |

VS.NET 2002's native solution, which compiles and links with VS.NET 2002 itself, is #3739.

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
  VS2005 set it in the project's Debugging properties). There are no symbols, only the maps (`build\obj\*.map`,
  `build\link7\gta_sa_nonmatching.map`).
- **IntelliSense** gets `src\`, the SDKs' headers in `deps\` and `src\Game\precompiled.h` as a forced include, with
  `NONMATCHING` defined in NonMatching.

## What it needs

- **Python 3** (3.8 or later). `ide.cmd` runs it with `GTASA_PYTHON` if that's set (a full path to `python.exe`),
  else the `py` launcher, else `python` from the `PATH`. Microsoft Store's `python` stub doesn't count. Matching needs
  `capstone` for the SecuROM pass: `py -3 -m pip install capstone`.
- **`deps\`**, the zip from `tools/package-deps.py` unzipped in the repository's root. No game files are needed to
  build.
- **GNU ld**, `i686-w64-mingw32-ld`, which both configurations still link with until Phase 2's LINK 7.0 build replaces
  it: MSYS2's `pacman -S mingw-w64-cross-mingw32-binutils`, which puts it in `C:\msys64\opt\bin`. `ide.py` finds it
  there by itself (with `C:\msys64\usr\bin` for its `msys-2.0.dll`), or anywhere on the `PATH`.

Nothing else: no compiler is installed, and the project files have no paths of anyone's machine in them.

## Keeping them current

The projects list every file of `src/` that git tracks, in filters by folder, to browse and search them. They're
written by `tools/gen-ide.py`, so after adding, removing or renaming a file of `src/` run

```sh
python3 tools/gen-ide.py          # writes ide/
python3 tools/gen-ide.py --check  # exits 1 if ide/ isn't what it would write
```

and commit what changed. The output only depends on the file list (the GUIDs come from fixed names), and it's CRLF, as
Visual Studio writes it (`.gitattributes` keeps it as it is). Don't edit the project files by hand: change
`tools/gen-ide.py` instead. Settings you change in the IDE that it keeps in the project file go when it's next
written; the ones in `.user`/`.suo` files stay.

## Not tried yet

These projects were written and checked on Linux (#3740's journal entry has how): the files are well-formed XML in
their formats, `ide.cmd`'s branches ran under wine's `cmd.exe` from a path with spaces and brackets, and the
commands it runs built both configurations. Opening them in each Visual Studio, the error list and the debugger haven't
been tried on Windows yet.
