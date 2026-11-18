# Third-party code

Library code the exe links is built or taken from the library itself, not decompiled, and isn't counted
(`tools/libraries.py`, `config/libraries.csv`, `config/libraries/<library>.csv` for where each code section goes and
`<library>-data.csv` for each data section, which `tools/library-rows.py` and `tools/library-data.py` write). What a
library's sections read that isn't placed from its objects, the asm's label for it, is in `<library>-references.csv`.

## Vendored: committed under thirdparty/

The three open-source libraries are compiled from their upstream release's files, committed byte for byte under
`thirdparty/`, as gtasa-android does. Nothing of them is downloaded.

| Library | Folder | In the exe | Compiled with |
|---|---|---|---|
| zlib 1.1.3 | `thirdparty/zlib-1.1.3` | RenderWare's rtpng, 7cfe00-7eb5c0 | VC6 SP5 + Processor Pack (RenderWare's) |
| libpng 1.0.12 | `thirdparty/libpng-1.0.12` | RenderWare's rtpng, 7cfe00-7eb5c0 | VC6 SP5 + Processor Pack (RenderWare's) |
| IJG libjpeg 6b | `thirdparty/jpeg-6b` | the game's, 5c26b0-5d0240 | cl 13 (the game's), as C++ |

- **Upstream only.** Each folder has the sources the exe has code of, the headers they include and the licence, and
  a `VENDOR.md` with the release's URL and sha256 and what was taken and left out. `.gitattributes` keeps git from
  converting their line endings.
- **Our changes are patches**, in `thirdparty/patches/<folder>/`: headers that go next to the library's files
  (libjpeg's `jconfig.h`, libpng's `pngrwreal.h`) and unified diffs (`*.patch`). `tools/libsource.py` reads the
  folder's `.c` and `.h` files, adds the headers and applies the diffs in memory, and compiles the result into
  `build/obj/libraries/<library>/`. libjpeg's are its configuration and the game's two changes; libpng's are
  RenderWare's float to int conversion. zlib has none.
- **Checking or updating a folder:** download the release from the URL in its `VENDOR.md` and run
  `tools/vendor-thirdparty.py <tarball>`. It tells the release by its sha256, reads the files out of it as data
  (nothing in it is run) and diffs them with the folder; `--update` writes them over it instead, keeping `VENDOR.md`.
- `config/libraries.csv` names the folder in a library's `path` (a path under `thirdparty/` is the repository's;
  every other is one of `deps/`), with its `toolchain` and `flags`, and no sha256: the vendor script is the check.

## Proprietary: kept in deps/

These are SDK binaries whose licences don't allow committing them. `tools/fetch-deps.sh` downloads them,
`extract-deps.sh` unpacks them and `package-deps.py` packs them into the CI zip. `libraries.py` checks a library
file `config/libraries.csv` names against its sha256 before taking its members.

- **Visual Studio .NET 2002's C runtime** (`deps/vc7`), the game's own, with the compiler itself.
- **The DirectX 9.0b SDK's `d3dx9.lib`** (`deps/dx90bsdk`): D3DX.
- **The QuickTime 6 SDK's `qtmlClient.lib`** (`deps/qt6sdk`): QuickTime for Windows' glue.
- **The DirectX 9.0b SDK's `dinput8.lib`** (`deps/dx90bsdk`): its `c_rgodfDIMouse2` and `c_rgodfDIJoy2` object
  formats (`dilib5.obj`, `dilib4.obj`), which the linker put in `.text` after `DirectInput8Create`'s thunk, and
  their `c_dfDIMouse2` and `c_dfDIJoystick2` data formats in `.rdata` (885660-885a6c).
- **The Windows Media Format 9 Series SDK** (`deps/wmfsdk9`, Microsoft's `WMFormatSDK.exe` from the Wayback Machine):
  not from `wmvcore.lib`, which has none of it, but from its headers, which UserTracks.cpp and AEWMADecoder.cpp
  include (`#include "../../../deps/wmfsdk9/sdk/include/wmsdk.h"`). `wmsdkidl.h`'s 139 GUIDs (85f440-860178) are
  `EXTERN_GUID`'s `selectany` definitions (RpcNdr.h's, `<initguid.h>` isn't needed), each a COMDAT placed one by
  one, and between them are `drmexternals.h`'s 28 `g_wszWMDRM_*` strings, last defined first; its `static const WCHAR *`
  pointers to them are each file's own `.data` (UserTracks.cpp's at 8cbab8, AEWMADecoder.cpp's at 8cc208). The
  `g_wszWM*` arrays of `wmsdkidl.h` are unreferenced `static const WCHAR[]` and dropped.
- **The DirectX 9.0b SDK's `dxguid.lib` and `strmiids.lib`, and the Platform SDK's `Uuid.Lib`** (`deps/dx90bsdk`,
  `deps/vc7`): the GUIDs in `.rdata`, one 16-byte section each, in their members' section order (`cguid_i.obj`'s
  `GUID_DEVINTERFACE_*` among them, which nothing in the game uses: the linker took the whole member). They're data
  alone, so these libraries have no code rows, only `-data.csv`.

## Not on disk: kept in asm/

- **Aladdin's HASP4 API** (401000-403d60, 77 functions, `Libraries/HASP`). Every code section of every `.lib` and
  `.obj` under `deps/` (445 files, about 145,000 sections of 5 bytes or more) was looked for in that range with its
  relocations masked (2026-11-16, lib11). None is there but one 11-byte run of VC10's `libcmt.lib` in the middle of
  `sub_4024C0`, which is chance. Without Aladdin's own object it stays asm/.
