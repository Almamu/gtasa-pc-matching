# Roadmap

Where the project is, and what's next, so everyone works towards the same goals. Update it when a phase moves.

## Where we are (2026-11-21)

- **Code: done.** Every game function (17,105) and every RenderWare function (1,540) is compiled from `src/` and
  byte-matches the 1.0 compact executable. `asm/text/` holds only Aladdin's HASP4 API (77 hand-written functions, no
  source exists).
- **Libraries: done** (#2745). The C runtime, D3DX, DirectInput, libjpeg, libpng, zlib and QuickTime are linked from the
  real libraries in `deps/` and `thirdparty/`, not their disassembly. The exceptions are in
  [docs/third-party.md](docs/third-party.md).
- **Data: almost done** (#2746). All but about 27 small files of `.data`, `.rdata` and `.bss` are placed from source;
  [docs/data-left.md](docs/data-left.md) lists each remaining one and why it's left.
- **Two executables from one tree.** The build makes the compact executable, and the patched one matching the Steam
  release, whose 204 rewritten functions are recompiled with VC10 (`dual`) and passed through the SecuROM step
  ([docs/steam.md](docs/steam.md)).
- **Real precompiled header** (`src/Game/precompiled.h`), as the original was built.

## Phase 1: finish the cleanup

The code matches; this phase is about the source being the original's, readable and honest.

1. **FAKEMATCH debt** (about 110 issues, label `cleanup`). Forms that give the bytes but that the evidence (Android's
   text, libGTASA's DWARF and line rows) doesn't back. All have been graded; what's left needs new evidence or a
   maintainer ruling. Rulings so far are in [CONTRIBUTING.md](CONTRIBUTING.md) and #3296.
2. **The last data** (#2746): mostly blocked by count-fragile functions (below) or by bytes nothing reads.
3. **Count-fragile functions.** About 19 functions follow their file's symbol count, so a header change can move them
   ([docs/decompiling.md](docs/decompiling.md#count-fragile-functions)). Every header move is paid with real Android or
   DWARF declarations (`tools/header-pool.py`, `tools/count-windows.py`); there are no pads.
4. **Names and intent**: real names from Android, libGTASA's DWARF or the SDK; otherwise fitting names marked "real name
   unknown" (#3299). Enums, defines and constants in place of numbers.
5. **Line layout** is left to an autoformatter, to be added once the cleanup settles.

## Phase 2: clean up the build

Today's build works on Linux (through wine) and Windows, but it needs Python, about 50 tools, binutils' GNU `ld` with a
generated linker script, and several post-link passes. The goal is a build that needs far less.

- Replace GNU `ld` and the linker script with the original's linker, VS.NET 2002's `LINK.EXE` 7.0, if its layout can be
  reproduced (object order, `/ORDER`, section and COMDAT placement). The original was linked this way, so this is the
  main research item.
- Reduce the post-link passes (the SecuROM step, the import table) to what an IDE can run as a post-build step.
- Keep `tools/build.py` as the reference build and the checker until the new build matches on its own.
- Separate the tools that are only for decompiling (try-func, data-rows, data-map, …) from the ones the build needs.

## Phase 3: IDE project files

Anyone should be able to build a matching executable from their IDE. Options (decision open):

| | VS.NET 2002 | VS2005 | VS2010 | VS2025 | Matches | Needs |
|-|-|-|-|-|-|-|
| A. Makefile (NMake) project calling the build | ✓ | ✓ | ✓ | ✓ | yes | Python, binutils |
| B. Native VS2002 solution, linked by LINK 7.0 | ✓ | | | | yes | Phase 2's linker work |
| C. MSBuild projects with a custom "v70" platform toolset driving cl 13 and VC6 | | | ✓ | ✓ | yes | Phase 2's linker work |
| D. Non-matching build with the IDE's own compiler | | | ✓ | ✓ | no | nothing extra |

Proposed order: A and D first (matching from any IDE now, plus a debuggable development build), then B once Phase 2's
linker work succeeds, then C for VS2010 and VS2025. VS2005's project format can't swap compilers, so it stays on A.

The matching build will always need the original compilers: cl 13.00.9466 (game), VC6 SP5 with the Processor Pack
(RenderWare), VC10 (the patched executable's `dual` functions) and ML 7 (the SecuROM slots). They're in `deps/`
(`tools/package-deps.py`), never in the repository, and neither are the game's files.

## Ground rules that don't change

- Code and data come only from the Android decompilation and its IDA database, or from reversing this binary.
- Every change keeps the build matching: `tools/build.py` ends in `matches` for both executables.
- See [CONTRIBUTING.md](CONTRIBUTING.md) and [docs/workflow.md](docs/workflow.md).
