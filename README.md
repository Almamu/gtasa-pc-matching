# gtasa-pc-matching

[![Decompiled](https://decompilati.onl/badge/grand-theft-auto-san-andreas-compact-exe.svg)](https://decompilati.onl/projects/grand-theft-auto-san-andreas-compact-exe)
[![Matching](https://decompilati.onl/badge/grand-theft-auto-san-andreas-compact-exe/matching.svg)](https://decompilati.onl/projects/grand-theft-auto-san-andreas-compact-exe)
[![Functions](https://decompilati.onl/badge/grand-theft-auto-san-andreas-compact-exe/functions.svg)](https://decompilati.onl/projects/grand-theft-auto-san-andreas-compact-exe)

A byte-matching decompilation of *Grand Theft Auto: San Andreas* 1.0 for PC, using the compact executable as its base.

This repository doesn't contain the game: you need your own copy to play what it builds. The executable's disassembly
is tracked in `asm/`, split by function, and rebuilds it byte for byte. Functions leave `asm/` one at a time as they're
translated to C++ in `src/`, and a linker script puts them in their place. Only the game's code and RenderWare get
decompiled: libraries are imported where they can be found.

## Building

```sh
direnv allow                       # or devenv shell
python3 tools/build.py             # must end with "matches"
python3 tools/build.py --nonmatching
```

The build needs VS.NET 2002 and the SDKs in `deps/` (`tools/extract-deps.sh`, or the zip from `tools/package-deps.py`),
which it runs directly on Windows and through wine elsewhere, and `i686-w64-mingw32-ld` from binutils on the `PATH`. It
doesn't need the game. zlib, libpng and libjpeg aren't in `deps/`: their releases' files are committed in `thirdparty/`
([docs/third-party.md](docs/third-party.md)). Of `tools/`, the build runs only the 16 tools in
[tools/README.md](tools/README.md)'s first group; the rest are for decompiling and checking.

From Visual Studio 2005, 2010 or any later one, open `ide/vs2005/`, `ide/vs2010/` or `ide/vs2025/`'s `gtasa.sln`: its
Matching and NonMatching configurations run these builds, with errors in the IDE's error list
([ide/README.md](ide/README.md)).

`tools/check-relocation.py` proves the game can move, and `tools/playtest.py` plays a build with scripted keys. Check what
it shows: a byte match can't tell whether moved code still works, and a build can look fine with no faults.

## Symbols for other tools

The matching build is the compact exe byte for byte, so every function and datum named here is at the compact exe's
address. `python3 tools/export-symbols.py` writes them to `build/gta_sa.symbols.txt`, one `address name` line each,
sorted by address, with the image base (`00401000 MD5Init`). Names are the linker's (cl's decorated C++ names, Android's
Itanium ones where a function is still asm), which the tools below demangle themselves; `--demangle` adds a readable
third column after a tab. It needs no build, but checks itself against `build/obj/gta_sa.map` when there is one. The
script's header says what's left out (placeholders such as `sub_`/`unk_`, and string and float constants unless
`--literals`).

- **IDA**: in the Python bar (`File > Script command`),
  `import ida_name; [ida_name.set_name(int(a, 16), n, ida_name.SN_NOCHECK | ida_name.SN_NOWARN | ida_name.SN_FORCE) for a, n in (l.split()[:2] for l in open(r"build/gta_sa.symbols.txt"))]`
  (give the file's full path; SN_FORCE adds a suffix to the few statics that share a name).
- **Ghidra**: its `ImportSymbolsScript.py` (Script Manager) reads `name address [f|l]`, the other column order:
  `tools/export-symbols.py --format ghidra` writes that, to `build/gta_sa.symbols.ghidra.txt`, `f` for functions.
- **x64dbg**: `tools/export-symbols.py --format x64dbg` writes a script of `lbl` commands,
  `build/gta_sa.symbols.x64dbg.txt`, for its Script tab (load, then run) with gta_sa.exe loaded.

Once the build links with LINK 7.0 by default (#3750), its PDB (`build/link7/`) will carry all of this and more:
types, statics, line numbers.

## Contributing

The code is split into chunks, each a
[GitHub issue](https://github.com/Almamu/gtasa-pc-matching/issues?q=is%3Aopen%20is%3Aissue%20label%3Adecomp-chunk)
listing its functions, which you claim by commenting. See [CONTRIBUTING.md](CONTRIBUTING.md),
[docs/workflow.md](docs/workflow.md) and [docs/decompiling.md](docs/decompiling.md). If you're working with an agent, start
with [docs/contributing-with-agents.md](docs/contributing-with-agents.md) and the `match-chunk` skill.

Code and data may only be copied from the Android decompilation (`../gtasa-android`) and its migrated IDA database, and
that's a different compiler and build, so check it against this binary. Everything else comes from reversing it. Don't
look at other GTA decompilations or reimplementations.

## AI-assisted decompilation

A large part of this project's work (the tools, the decompilation setup and the decompiled code) has been done with AI
coding agents (Claude Code), under human supervision and review. That's the main way the project makes progress and it's
expected to stay that way. What follows from it:

- **Nothing is trusted on the AI's say-so.** A function counts as decompiled only when a clean build rebuilds the
  executable byte-identical with it, whoever (or whatever) wrote it.
- **Contributions from AI-assisted work are welcome**, including with your own AI tooling, as long as they meet the same
  standard: the executable stays byte-identical, and nothing is presented as more certain than it is. [CONTRIBUTING.md](CONTRIBUTING.md) and
  [docs/decompiling.md](docs/decompiling.md) are written so that a fresh agent session (or a person) has the context it needs.
- **Names stay honest.** A placeholder (`sub_7A71CB`, `unk_8D6410`, `m_04`) is a valid name. Replace it only when the
  meaning is clear; an invented name is worse than a placeholder.
- **People make the calls that matter:** what gets merged, how the project is organised, and any judgement that isn't
  mechanical verification.

If that makes this a project you'd rather not contribute to, that's a reasonable position; just know it going in.
