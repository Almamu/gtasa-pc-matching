# tools/

Every tool is run from the repository's root as `python3 tools/<name>`. Only the first group is needed to build the
game: the rest are for getting the toolchain, for working on the code and for the project's upkeep.

`tools/check-build-tools.py` checks that every file here is in one group below, and that no tool of "The build" imports
or runs a tool outside it (`--list` prints that group), so the build keeps needing only these. Run it after adding a
tool, or an import or a run between tools.

## The build

What `modern.py` (the Windows exes) and the ports' CMake (`port/linux/CMakeLists.txt`, Linux and macOS) run, and
everything those import or run in turn. Besides these the Windows builds need Python 3.8 or later and `deps/` (and wine
off Windows, for VC7's rc.exe).

| Tool | What it does |
|---|---|
| `modern.py` | Compiles `src/` with clang for Windows, against `deps/`'s headers, and reports what each file gives; `--link` links the 32-bit exe, `--link --x64` the 64-bit one (#3741, #4684, #4835, [ide/README.md](../ide/README.md)) |
| `modernlink.py` | `modern.py --link`'s link: clang's objects of `src/`, libjpeg, libpng and zlib, the resources and the libraries of `deps/`, linked by lld-link (#4684) |
| `modernx64.py` | `modern.py --link --x64`'s build: ide/vs2025's Normal x64 units compiled by clang against MSVC's and the Windows SDK's headers and linked by lld-link with their x64 libraries and the renderers, into `build/modern-x64-link/gta_sa.exe` (#4835) |
| `modernrender.py` | `modernlink.py`'s and `modernx64.py`'s renderers: RWMBR's OpenGL and Vulkan sets compiled for i686 or x86-64 Windows beside PC's D3D9 driver, their shared names prefixed per set and dispatched through a generated table (#4688, #4724) |
| `vkspirv.py` | `modernrender.py`'s SPIR-V table for the Vulkan renderer, compiled on the host with glslc for every shader flag set the port can ask for (`reachable()`, #4728) and those `port/windows/renderer/vulkan-shaders.txt` adds (`--merge`, `--check`) |
| `project.py` | Reads the Visual Studio projects, `ide/vs2025/*.vcxproj`: every unit and its settings (`--units`) |
| `libsource.py` | zlib, libpng and libjpeg from their releases in `thirdparty/`; writes the patched copies in `thirdparty/prepared/` (`--check`) |
| `vc7.py` | Finds LLVM's tools and runs `deps/`'s VC7 tools (natively on Windows, through wine elsewhere) |
| `linksymbols.py` | Each build's symbols file next to its exe, `address name` lines from its own map or ELF (`build/modern*/gta_sa.symbols.txt`, the Linux port's `gta_sa.symbols.txt`) (#4750) |

## Getting the toolchain

| Tool | What it does |
|---|---|
| `fetch-deps.py` | Downloads what `deps/` is made from, from each piece's original or archived download, and checks its sha256 (no game file); Windows too |
| `fetch-deps.sh` | Runs `fetch-deps.py` |
| `extract-deps.sh` | Unpacks it in place (bash: on Windows, from MSYS2) |
| `extract-psdk.py` | Rebuilds VC7's PlatformSDK from VS_SETUP.MSI (`extract-deps.sh`) |
| `mdf-to-iso.py` | Turns VC6's CD image into an ISO (`extract-deps.sh`) |
| `package-deps.py` | Packs `deps/`'s toolchain into the public zip (README.md), which the pipelines download too |
| `deps-zip.sha256` | The public zip's sha256, which README.md and the pipelines check the download against and key it by; `package-deps.py` writes it |

## Working on the code

| Tool | What it does |
|---|---|
| `check-build-tools.py` | Checks this file's groups (above) |
| `playtest.py` | Plays a Windows build under wine with scripted keys (`tools/playtest/`: the default script and the ALSA settings) |
| `cheat-keys.py` | Writes `src/Game/Control/CheatKeys.h` |
| `model-ids.py` | Writes `src/Game/Core/ModelIds.h` from the game's data files |
| `vendor-thirdparty.py` | Re-creates a library of `thirdparty/` from its release, or diffs it |
| `bare-literals.py` | Counts the bare numeric literals left in `src/` by #4452's categories, per directory or file (`--per-file`, `--list`), for its named constants |

## The project's upkeep

| Tool | What it does |
|---|---|
| `build-scm.py` | The game's scripts from source (#5055): builds `scm/compiler` (sa_script_compiler's Linux command line) and compiles `scm/sources` (sa_scm_sources) into `build/scm/main.scm` and `script.img`; `--check` holds the base (`scm/base-commit`) to the 1.0 files |
| `release-notes.py` | A release's notes from git's history and `gh`: the fixes, the script fixes (`scm/sources`' commits after its base), the ports' changes, the build's and tools' since the previous tag, each with its pull request |
