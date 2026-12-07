# 2026-12-04: release.yml, tagged releases with debug info and a changelog (rel1)

**Done**

- `.github/workflows/release.yml`: a tag `v*` builds every player build from that commit and publishes a GitHub
  Release; `workflow_dispatch` (a version input) is a dry run that makes a draft. Jobs: `windows-x86` (the matching
  build, then `modern.py --link --opt --fixes` in `nix/ci-shell.nix --arg modern true`, zipped with its PDB and
  symbols file; it also uploads `report.json` for the notes' progress line), `spirv` (the Vulkan SPIR-V table, glslc on
  Linux), `windows-x64` (`modern.py --link --x64 --opt --fixes` on `windows-2025` with its Visual Studio's MSVC and SDK,
  LLVM preinstalled, the table from `spirv`; zipped with its PDB, D3DX9_43/OpenAL Soft/FFmpeg DLLs and their
  licences), `linux` (x86-64, i386, aarch64 from a clean Ubuntu 24.04's packages, aarch64 natively on
  `ubuntu-24.04-arm`; start check, GL ES and Vulkan render checks on the packaged binary; DWARF split to a `-debug`
  tarball with a `.gnu_debuglink`), `macos` (macos-port.yml called as a reusable workflow), and `release` (names,
  SHA256SUMS, notes, `gh release create`).
- macos-port.yml: `workflow_call`; each arch writes its dSYM with dsymutil while its objects exist; the universal job
  joins the two with lipo and checks the UUIDs against the .app's; downloads by name (a caller's run has other
  artifacts).
- `tools/release-notes.py`: the notes from git and gh, grouped (fixes, ports, build and tools, decompilation as a
  count with progress). With no earlier tag it covers everything since sa_modern#4428 (the Linux port's start).
- `nix/ci-shell.nix --arg modern true`: clang, lld, LLVM and shaderc on top of the CI shell (default unchanged).
- README: a Releases section (assets, cutting one, the dry run, the debug files in VS/x64dbg/IDA, gdb, lldb).

**Tested** (dry run, run 47396284382 on this branch through a temporary branch trigger, removed before review): every
job passed and the draft had all 11 assets; then the draft was deleted (no tag was made). The x86-64 tarball's binary,
in a clean `ubuntu:24.04` container with the README's packages, ran headless (SDL offscreen, llvmpipe,
`GTASA_PORT_SELECT=ok`) with deps/game to game state 7, the front end; gdb read `CGame::Process`'s lines and locals
from the debug tarball through the debuglink. The universal .app passed macos-port.yml's starts and Metal render
check, and its dSYM's UUIDs are the .app's. The two Windows zips weren't run (no Windows machine in CI).

**Learned**

- Windows runners have Strawberry Perl's `pkg-config.bat` on the PATH: `shutil.which` finds it, `subprocess.run`
  by the bare name doesn't (FileNotFoundError in `modernrender.gl_headers`): now run by its path, failures ignored.
- In a container job `${{ runner.temp }}` is the host's path; files for upload-artifact go in the workspace.
- `windows-2025` has Visual Studio 18 (MSVC 14.52.37025), Windows SDK 10.0.26100.0 and LLVM 20.1.8:
  `modern.py --link --x64` finds them all by itself.

**Decided**

- Linux debug info as a separate tarball (`--only-keep-debug` + `--strip-debug` keeping `.symtab`, so backtraces have
  names without it); Windows PDBs inside the main zip (found next to the exe); macOS dSYM in its own zip.
- Linux libraries documented, not bundled: the binaries load Ubuntu 24.04's sonames (FFmpeg 6).
- aarch64 built natively on GitHub's arm64 runner (free now the repository is public) rather than the nix cross build,
  whose binary points into /nix/store: it's a distribution-usable binary and gets the same start checks on llvmpipe.

**Next**

- The user picks the first version number and pushes the tag.
