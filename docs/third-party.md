# Third-party code

Library code the game links is built or taken from the library itself, not decompiled. (The matching decompilation's
records of where each library's code and data sit in the original exe are
[gtasa-windows-matching](https://github.com/Almamu/gtasa-windows-matching)'s.)

## Vendored: committed under thirdparty/

The three open-source libraries are compiled from their upstream release's files, committed byte for byte under
`thirdparty/`, as gtasa-android does. Nothing of them is downloaded.

| Library | Folder | In the exe | Compiled with |
|---|---|---|---|
| zlib 1.1.3 | `thirdparty/zlib-1.1.3` | RenderWare's rtpng, 7cfe00-7eb5c0 | VC6 SP5 + Processor Pack, RenderWare's flags (`/O2 /Gy /GX /MT /G5 /Ob2`) |
| libpng 1.0.12 | `thirdparty/libpng-1.0.12` | RenderWare's rtpng, 7cfe00-7eb5c0 | VC6 SP5 + Processor Pack, RenderWare's flags and libpng's configuration |
| IJG libjpeg 6b | `thirdparty/jpeg-6b` | the game's, 5c26b0-5d0240 | cl 13 (the game's), as C++ |

- **Upstream only.** Each folder has the sources the exe has code of, the headers they include and the licence, and
  a `VENDOR.md` with the release's URL and sha256 and what was taken and left out. `.gitattributes` keeps git from
  converting their line endings.
- **Our changes are patches**, in `thirdparty/patches/<folder>/`: headers that go next to the library's files
  (libjpeg's `jconfig.h`, libpng's `pngrwreal.h`) and unified diffs (`*.patch`). libjpeg's are its configuration and
  the game's two changes; libpng's are RenderWare's float to int conversion. zlib has none.
- **Compiled from checked-in copies** (#4817): `thirdparty/prepared/<folder>/` is the folder's `.c` and `.h` files with
  the headers added and the diffs applied, written by `tools/libsource.py` (run as a script; `--check` compares, and
  `verify.yml` runs it). The Windows x86 exe (`tools/modernlink.py`) and the Linux and macOS port
  (`port/linux/tools/thirdparty.py`) compile these files; zlib is compiled from `thirdparty/zlib-1.1.3` as it is. The
  diffs stay as the record of what changed. Don't edit the copies: change a patch and run `tools/libsource.py`.
- **Checking or updating a folder:** download the release from the URL in its `VENDOR.md` and run
  `tools/vendor-thirdparty.py <tarball>`. It tells the release by its sha256, reads the files out of it as data
  (nothing in it is run) and diffs them with the folder; `--update` writes them over it instead, keeping `VENDOR.md`.

## Headers for the clang-built exe's renderers

The headers `tools/modern.py --link`'s OpenGL and Vulkan renderers compile
against (`tools/modernrender.py`, #4713), committed so that a Windows machine with only LLVM's installer has them.
Each folder's `VENDOR.md` gives the upstream commit, the files taken (only the ones the build includes) and their
sha256; the files are byte for byte upstream's, with their licence headers. `GTASA_RENDER_INCLUDE` overrides them.

| Headers | Folder | Upstream | Licence |
|---|---|---|---|
| GL ES 2, EGL, KHR | `thirdparty/khronos` | OpenGL-Registry `6af574a1`, EGL-Registry `aa39a347` | MIT (`gl2.h`, `gl2ext.h`, `khrplatform.h`), Apache-2.0 (`gl2platform.h`, `egl.h`, `eglplatform.h`) |
| Vulkan 1.4.357 | `thirdparty/vulkan-headers-1.4.357` | Vulkan-Headers `v1.4.357` (`e3b1eec0`) | Apache-2.0 OR MIT |

## Libraries for the IDE projects' Normal configuration

The libraries the IDE projects' Normal configuration (`ide/README.md`, #4835)
compiles as static-library projects of its solutions, for Win32 and x64, in place of the Ogg Vorbis 1.0.1 SDK's
32-bit `vorbisfile.lib` (the game's `vorbisFile.dll`). Each folder's `VENDOR.md` gives the release's URL, sha256 and
what was taken; the files are byte for byte upstream's, and `tools/vendor-thirdparty.py` checks them against the
release's tarball. The Linux port takes its system's libogg and libvorbis instead.

| Library | Folder | Upstream | Licence |
|---|---|---|---|
| libogg 1.3.6 | `thirdparty/libogg-1.3.6` | Xiph's `libogg-1.3.6.tar.gz` (16 June 2025) | BSD-3-Clause |
| libvorbis 1.3.7 | `thirdparty/libvorbis-1.3.7` | Xiph's `libvorbis-1.3.7.tar.gz` (4 July 2020): the decoder and `vorbisfile`, no encoder | BSD-3-Clause |

## Open source, prebuilt: kept in deps/

The IDE projects' Normal configuration in vs2025 (#4835, the user's choice of 2026-12-02) links two LGPL libraries
dynamically, from their publishers' Windows builds: `tools/fetch-deps.py` downloads them (each checked against its
sha256), `extract-deps.sh` keeps what the build needs in `build/` and `package-deps.py` packs that into the deps zip.
Their DLLs go next to `gta_sa.exe` with their licences. They're not committed: they're binaries, and large.

- **OpenAL Soft 1.25.2** (`deps/openal-soft`, `openal-soft-1.25.2-bin.zip` from openal-soft.org, 18,574,944 bytes,
  sha256 `67a0c4b8...`, the same file as the GitHub release's, whose sha256 GitHub lists; no signature is published):
  its `AL/` headers, Win32's and Win64's `OpenAL32.lib` and `soft_oal.dll` (kept as `OpenAL32.dll`), `COPYING`
  (LGPL-2.1-or-later) and `LICENSE-pffft`. The Linux port's DirectSound on OpenAL (`port/linux/audio/dsound_openal.cpp`)
  runs on it, with EAX's reverb on EFX, in place of DirectSound and Creative's `EAX.DLL`.
- **FFmpeg 8.1.4, LGPL shared build for 64-bit Windows** (`deps/ffmpeg-win64`, BtbN's FFmpeg-Builds
  `ffmpeg-n8.1.4-win64-lgpl-shared-8.1.zip` of the 2026-12-02 autobuild, 81,589,117 bytes, sha256 `0bb240b7...` as the
  GitHub release lists it): the `libavformat`, `libavcodec`, `libavutil` and `libswresample` headers, import
  libraries and DLLs, and the build's `LICENSE.txt` (LGPL-3.0-or-later: the build enables version 3). x64's user
  tracks decoder (`port/linux/audio/usertracks_ffmpeg.cpp`) in place of QuickTime. BtbN keeps an autobuild for a
  limited time, so the URL may go: the deps zip carries the files.

## Proprietary: kept in deps/

These are SDK binaries whose licences don't allow committing them. `tools/fetch-deps.sh` downloads them,
`extract-deps.sh` unpacks them and `package-deps.py` packs them into the CI zip.

- **Visual Studio .NET 2002's C runtime** (`deps/vc7`), the game's own, which the 32-bit clang exe links, with its
  headers, its Platform SDK and `rc.exe` (the resources).
- **The DirectX 9.0b SDK's `d3dx9.lib`** (`deps/dx90bsdk`): D3DX.
- **The QuickTime 6 SDK's `qtmlClient.lib`** (`deps/qt6sdk`): QuickTime for Windows' glue.
- **Microsoft's `Microsoft.DXSDK.D3DX` package 9.29.952.8** (`deps/dxsdk-d3dx`, nuget.org's
  `microsoft.dxsdk.d3dx.9.29.952.8.nupkg`, sha256 `ead0906a...`, signed by Microsoft Corporation and countersigned by
  nuget.org): the June 2010 DirectX SDK's D3DX9 for the IDE projects' Normal x64 only, which links its x64
  `d3dx9.lib` (`d3dx9_43.dll`'s import library) and copies `d3dx9_43.dll` next to the exe. DirectX 9.0b has no 64-bit
  `d3dx9.lib`. Its licence (`build/LICENSE.txt`) lets the DLL be distributed with an application, not the package
  itself, so it's fetched from nuget.org, not committed.
- **The DirectX 9.0b SDK's `dinput8.lib`** (`deps/dx90bsdk`): its `c_rgodfDIMouse2` and `c_rgodfDIJoy2` object
  formats (`dilib5.obj`, `dilib4.obj`), which the linker put in `.text` after `DirectInput8Create`'s thunk, and
  their `c_dfDIMouse2` and `c_dfDIJoystick2` data formats in `.rdata` (885660-885a6c).
- **The Windows Media Format 9 Series SDK** (`deps/wmfsdk9`, Microsoft's `WMFormatSDK.exe` from the Wayback Machine):
  not from `wmvcore.lib`, which has none of it, but from its headers, which AEUserRadioTrackManager.cpp and
  AEWMADecoder.cpp include (`#include "../../../deps/wmfsdk9/sdk/include/wmsdk.h"`). `wmsdkidl.h`'s 139 GUIDs
  (85f440-860178) are `EXTERN_GUID`'s `selectany` definitions (RpcNdr.h's, `<initguid.h>` isn't needed), each a COMDAT
  placed one by one, and between them are `drmexternals.h`'s 28 `g_wszWMDRM_*` strings, last defined first; its `static
  const WCHAR *` pointers to them are each file's own `.data` (AEUserRadioTrackManager.cpp's at 8cbab8,
  AEWMADecoder.cpp's at 8cc208). The `g_wszWM*` arrays of `wmsdkidl.h` are unreferenced `static const WCHAR[]` and
  dropped.
- **The Ogg Vorbis win32 SDK 1.0.1** (`deps/oggvorbis-win32sdk-1.0.1`, vorbis.com's `OggVorbis-win32sdk-1.0.1.zip` of
  Nov 2003 from the Wayback Machine): AEVorbisDecoder.h includes its `<vorbis/vorbisfile.h>` (with `codec.h` and
  `<ogg/ogg.h>`; `modern.py` has its `include` folder on the path) for `ov_callbacks`, `OggVorbis_File`, `vorbis_info`
  and the seven `ov_*` functions the game calls, and both links take its `lib/vorbisfile.lib`, a VC6 import library
  whose hints are the exe's (`ov_clear` 2, `ov_info` 7, `ov_open_callbacks` 9, `ov_read` 20, `ov_time_seek` 28,
  `ov_time_tell` 32, `ov_time_total` 33). It replaced a hand-written `config/imports/vorbisfile.def` and declarations.
- **Creative's EAX 4.0 `eax.h`** (`deps/eax40/include`, revision 1.6.3 of 21 February 2003, as Jedi Academy's released
  source has it): `EAXDirectSoundCreate8`'s declaration and the SDK's 22 GUIDs, which equal the exe's 85eedc-85f03c
  byte for byte, last defined first.
- **Creative's EAX Unified `eax.lib`** (`deps/eax-unified/lib`, 2,432 bytes, as the EAX 2.0 SDK in Dark Basic Pro's
  released source has it; OpenXRay's copy has the same entries): EAX.DLL's import library, by ordinal only
  (`EAXDirectSoundCreate` 5, `EAXDirectSoundCreate8` 6, `GetCurrentVersion` 7); both links take it for the exe's one
  EAX import. It replaced a hand-written `config/imports/eax.def`; Creative's EAX 4.0 Unified SDK download is
  login-only and was never archived.
- **The DirectX 9.0b SDK's `dxguid.lib` and `strmiids.lib`, and the Platform SDK's `Uuid.Lib`** (`deps/dx90bsdk`,
  `deps/vc7`): the GUIDs in `.rdata`, one 16-byte section each, in their members' section order (`cguid_i.obj`'s
  `GUID_DEVINTERFACE_*` among them, which nothing in the game uses: the linker took the whole member). They're data
  alone, so these libraries have no code rows, only `-data.csv`.

## Fixes from SilentPatch

Some fixes of PC's own bugs come from SilentPatch for GTA San Andreas, by Adrian Zdanowicz (Silent), used with his permission
(the user, 2026-12-04) and under its MIT licence, kept in `thirdparty/silentpatch/LICENSE` (from
https://github.com/CookiePLMonster/SilentPatch, `LICENSE` on master). SilentPatch patches the released exe at run time;
here a fix is rewritten as plain source, with no hooks or byte patches (until 2026-12-07 under `GTA_FIXES`, so that
the matching builds were unchanged).

- **Each fix is credited where it is:** a `// Fix from SilentPatch (MIT, by Silent): <what>` comment at the code, and
  "from SilentPatch" in its pull request and in its entry on the wiki's
  [Fixes](https://github.com/Almamu/sa_modern/wiki/Fixes) page.
- **Only SilentPatch, only for fixes.** The decompiled code comes from the Android decompilation and our own reversing
  alone, and no other fix or patch project, mod or decompilation is a source.
