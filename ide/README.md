# IDE projects and the Windows builds

`vs2025/gtasa.sln` is a Visual Studio solution (Visual Studio 2012 and later: 2017, 2019, 2022, 2026) of the game,
RenderWare, zlib, libpng, libjpeg, libogg and libvorbis, with one configuration, **Normal**, for **Win32** and **x64**:
the game built by the installed Visual Studio's own toolset and newest Windows 10/11 SDK, as any Visual Studio project
is. The source files, include folders, defines and libraries are in the project files, and Visual Studio compiles and
links them itself: no Python, no build events, no custom build steps, nothing generated at build time. Build, get
`gta_sa.exe`, debug it with its PDB. It has PC's D3D9 renderer only; the releases' exes, with the OpenGL and Vulkan
renderers too, are `tools/modern.py`'s ([A modern compiler](#a-modern-compiler-3741)).

The byte-matching build (VS.NET 2002's cl 13, VC6, LINK 7.0, and the vs2002, vs2005 and vs2010 solutions that ran
them) is [gtasa-windows-matching](https://github.com/Almamu/gtasa-windows-matching)'s, sa_modern's upstream.

`vs2025/`'s projects are read by `tools/project.py` too: `modern.py --link --x64` compiles the Normal|x64 units with
clang ([The 64-bit exe](#the-64-bit-exe---link---x64-4835)).

### What builds where (2026-12-03, #4839)

All on the user's Windows 11 laptop (i7, GTX 1050 and HD 630); "plays" is the scene hook's Grove Street at noon
(`port/linux/tools/scene-hook.patch`, applied to a scratch copy only), reached and held for its 200 frames.

| Configuration | Built with | Result |
|---|---|---|
| vs2025, Normal Win32 | Visual Studio 2026 (18.12, MSVC 14.52, Windows SDK 10.0.26100) | **builds and plays** 0 errors, about 550 warnings (C4838 narrowing in braces, C5287 enums compared across types, ...); the exe, with the scene hook, reached the world (Grove Street at noon, 106 fps on the HD 630) |
| vs2025, Normal x64 | the same | **builds and plays** (#4835): 0 errors, no pointer truncation (C4311); the exe, with the scene hook, reached the main menu (through the intro's movies too, which ran their length as Win32's did) and Grove Street on the GTX 1050 (108 fps) and the HD 630 (103 fps), and its saves and the Win32 exe's load in each other: [x64](#x64-4835). Rebuilt without `ddraw.lib` (#4900, ide9): Grove Street again (110 fps, GTX 1050) |

### x64 (#4835)

Normal x64 builds and plays (Visual Studio 2026, the user's laptop, 2026-12-02, with #4834 merged); clang and
`lld-link` build the same configuration with the renderer choice, [`modern.py --link --x64`](#the-64-bit-exe---link---x64-4835). What it takes in
place of the 32-bit libraries:

- **D3DX9**: RenderWare's D3D9 driver calls `D3DXAssembleShader` (its vertex shaders are assembled from text at run
  time) and six of D3DX's matrix and vector functions. x64 links `d3dx9.lib` from Microsoft's `Microsoft.DXSDK.D3DX`
  package (`deps\dxsdk-d3dx`, fetched from nuget.org by `tools/fetch-deps.py`), the import library of
  `d3dx9_43.dll`. The game's files include DirectX 9.0b's D3DX headers by their path, and what they call is declared
  the same in both, but one flag isn't: 9.0b's `D3DXSHADER_SKIPVALIDATION` is `1 << 2`, which is
  `D3DXSHADER_SKIPOPTIMIZATION` to `d3dx9_43.dll`, and its assembler refuses it. `d3d9vertexshader.c` passes the DLL's
  `1 << 1` on `_WIN64` (x64c): until then no vertex shader assembled, and the peds and CJ weren't drawn. `d3dx9_43.dll` isn't part of Windows: vs2025 copies it next to `gta_sa.exe`; for vs2010, or to run the exe from the game's folder, copy `deps\dxsdk-d3dx\build\native\release\bin\x64\D3DX9_43.dll`
  there.
- **Ogg Vorbis**: `libogg` 1.3.6 and `libvorbis` 1.3.7 from Xiph's releases, projects of the solution, static, for
  both platforms (Win32 too, which no longer needs `vorbisFile.dll`).
- **EAX** (vs2010; vs2025's is OpenAL Soft's, [below](#eax-and-quicktime-on-openal-soft-and-ffmpeg-vs2025-4835)):
  Creative's `EAX.DLL` has no 64-bit build. With `GTASA_PORT_NO_EAX` (`AEAudioHardwarePC.cpp`) the device
  is DirectSound's own (`DirectSoundCreate8`), as on a sound card without EAX: `InitialiseEAX`'s property sets fail
  and the game plays without its reverb, as PC does there (on Windows Vista and later, without Creative's ALchemy,
  that's every card).
- **QuickTime** (vs2010; vs2025's is FFmpeg's): no 64-bit library either. With `GTASA_PORT_NO_QUICKTIME` (`AudioFileQT.cpp`) `loadQuickTime` is
  false, as on a PC without QuickTime: the user track player plays `.mp3` and `.wma` through Windows Media
  (`wmvcore.dll`, which 64-bit Windows has) and `.ogg` and `.wav` with its own decoders; `.aac`, `.m4a` and `.mov`
  aren't played. The movies are DirectShow's (`osw.cpp`), which 64-bit Windows has, so they play.
- **DirectDraw's import library**: x64 links no `ddraw.lib` (#4900; VS2010's SDKs and the DirectX SDK have no x64
  one): `ddrawGetAvailableVidMem` (`osw.cpp`) gets `DirectDrawCreateEx` from `DDRAW.DLL` at run time under `GTA_PORT`
  and `_WIN64`, and `ddraw.dll` isn't delay-loaded there.
- **Direct3D 8's DLL**: `GetDirectXVersion` (`osw.cpp`) tests for DirectX 8 by loading `D3D8.DLL`, which has no
  64-bit build on any Windows (64-bit Windows has it in `SysWOW64` only), so x64 would stop with "DirectX 9 is
  required": under `GTA_PORT` and `_WIN64` that test is left out and `D3D9.DLL`'s decides.
- **64-bit pointers**: the 13 truncations of a pointer to 32 bits that MSVC reports (C4311: `AEStreamingChannel.cpp`'s
  buffer offsets, `CustomBuildingDNPipeline.cpp`'s atomic spread, RenderWare's `d3d9rendst.c` render-state value,
  `skind3d9.c`'s constant count, `stdkey.c`'s frame offset and `world\pipe\p2\mbr\native.c`'s material indices) go
  through `uintptr_t` under `GTA_PORT`, as the Linux port's x86-64 fixes do; x64 reports none now. The 64 widenings
  of a 32-bit value to a pointer left (C4312) are values passed through a `void *` (render states, callbacks' data)
  and RenderWare's `0xffffffff` sentinels, which are fine. The car env map plugin's DFF data
  (`CustomCarEnvMapPipeline.cpp`) is PC's 24 bytes with a 32-bit pointer in them: under `GTA_PORT` and `_WIN64` it's
  read with the pointer left NULL and written with PC's size, as the Linux port's x86-64 build does (#4668); without
  that, the first car crashed in `RwD3D9SetTexture`.

### EAX and QuickTime on OpenAL Soft and FFmpeg (vs2025, #4835)

vs2025's Normal takes the Linux port's replacements for them (the user's choice, 2026-12-02), on prebuilt libraries
in `deps\` (`tools/fetch-deps.py` and `extract-deps.sh`, or the deps zip), linked dynamically: their DLLs are copied
next to `gta_sa.exe` by Copy file items (`CopyFileToFolders`), nothing run at build time. Only Visual Studio 2019 and
later read their headers (C99's and C++11's), so vs2010 and vs2005 keep what's above.

- **EAX**, Win32 and x64 (`GTASA_PORT_AUDIO_OPENAL`): `port\linux\audio\dsound_openal.cpp`, the DirectSound 8 the
  game's audio units call written on OpenAL Soft, is compiled into the game in place of DirectSound's `dsound.lib`
  and Creative's `eax.lib`: `AEAudioHardwarePC.cpp`'s `EAXDirectSoundCreate8` and `osw.cpp`'s `DirectSoundCreate8`
  are its. EAX 4.0's FXSlot0 reverb is an EFX EAX-reverb effect loaded with Creative's preset for each environment
  (OpenAL Soft's `efx-presets.h`), each source's Room its send to it, so `InitialiseEAX` succeeds and PC's zone and
  interior reverbs play, on any sound card (Creative's `EAX.DLL` gives none on Windows Vista and later without
  ALchemy) and on x64. On Windows the file is compiled against the SDK's `dsound.h`, as the game is, with the
  interfaces' methods PC never calls refused. OpenAL Soft 1.25.2's `soft_oal.dll` is copied as `OpenAL32.dll` (its
  readme's name for it), Win32's or Win64's. `GTASA_PORT_TRACE` (any value) prints the device and each EAX change to
  stderr, `GTASA_PORT_EAX=0` turns the reverb off, and OpenAL Soft's own settings apply (`%APPDATA%\alsoft.ini`,
  `ALSOFT_CONF`, `ALSOFT_DRIVERS`). The link warns that `EAXDirectSoundCreate8`, which `eax.h` declares
  `__declspec(dllimport)`, is defined in the exe (LNK4217): that's expected.
- **QuickTime**, x64 (`GTASA_PORT_USERTRACKS_FFMPEG`): `port\linux\audio\usertracks_ffmpeg.cpp`'s `CAudioFileQT`
  (FFmpeg 8.1.4's `avformat`, `avcodec`, `avutil` and `swresample`, BtbN's LGPL shared build) stands for
  `AudioFileQT.cpp`, which x64 leaves out: `.aac`, `.m4a`, `.mov` and `.mp3` user tracks are decoded to 16-bit stereo
  at 44100 Hz, as QuickTime's sound converter gave them. Windows Media stays `wmvcore.dll`'s (`AEWMADecoder.cpp`).
  Win32 keeps QuickTime 6's `qtmlClient.lib` (there's no official 32-bit LGPL FFmpeg build), so it plays those
  tracks where QuickTime for Windows is installed, as PC does.

Tried on the user's laptop (Visual Studio 2026, 2026-12-02, #4834 merged, the scene hook and a scratch switch that
scans the user tracks and retunes the player's car to the MP3 player): Win32 and x64 build with 0 errors; on the GTX
1050 and the HD 630 both open OpenAL Soft on the laptop's speakers with "EAX on EFX", and in CJ's house (area 3) the
reverb goes to EAX's living room at -1200 mB (environment 4) as PC's interiors do. x64 decoded `.m4a` and ADTS `.aac`
(AAC) tracks; OpenAL Soft's wave writer recorded each track's tone at -26 dB for its 12 s: on the GTX 1050 the two
in turn for the run's 40 s, on the HD 630 the first, after which the second was opened and stayed silent (one of the
MP3 player's stalls in PC's own code that the Linux port found, #4696 and #4697, fixed under `GTA_FIXES`, which
Normal didn't define then). With `GTA_FIXES` in Normal (ide4, the same day) the stall is gone: x64 played the `.m4a`
and the `.aac` in turn for the whole run on both GPUs (six tracks in 65 s), and Win32 a 48 kHz `.wma` and a 44.1 kHz
`.ogg` in turn on both GPUs (and the `.wma` with a 44.1 kHz `.wma` on the HD 630), where the build without
`GTA_FIXES` went silent after its first track on the HD 630. Win32's `.mp3` goes to Windows Media without QuickTime
(`AEUserRadioTrackManager.cpp`), and there it didn't play, with `GTA_FIXES` or without: the player skipped it or went
silent on it (a separate matter, not looked into). Win32 scanned the same tracks as QuickTime's, which the laptop doesn't have, so it didn't play them, as PC
doesn't there.

Licences: OpenAL Soft is LGPL-2.1-or-later and BtbN's FFmpeg build LGPL-3.0-or-later; both are used as DLLs, and
their licence files are in `deps\openal-soft\build` (`COPYING`, `LICENSE-pffft`) and `deps\ffmpeg-win64\build`
(`LICENSE.txt`), to ship with them.

## A modern compiler (#3741)

A command-line build (the IDE projects don't run it: their Normal is Visual Studio's own compiler), and what the
releases' Windows exes are: `--link` makes a running exe of it ([below](#the-link---link-4684)). `tools/modern.py`
compiles every `.cpp` and `.c` of `src/` with clang as a Windows x86 compiler, against the original's headers (`src\`,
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
| `-funsigned-char`, `-include src/Game/precompiled.h` (game files only) | the original's `/J` and the precompiled header's text, as a forced include |
| `-DNOASM` | RenderWare's headers' own switch for `RwFastRealToUInt32Inline`, whose `__asm FLD DWord Ptr[x]` clang can't read: its C form instead |
| `-nostdlibinc`, then `-I src`, then `-isystem` for the rest in cl's order | deps/'s headers, not a Visual Studio clang would look for; deps/'s warnings aren't counted |
| `-fno-threadsafe-statics -fno-sized-deallocation -fno-exceptions` | so the objects need nothing VC7's LIBCMT lacks: `_Init_thread_header`, sized `operator delete`, `__CxxFrameHandler3`. The game throws and catches nothing, and VC7's STL leaves out its `try` blocks without `_CPPUNWIND` |
| `-fno-rtti` | cl 13's default, as the original had no `/GR`: no `??_R` type descriptors |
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

**What was fixed in `src/`** (#3741), none of it changing a byte of the matching build:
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
clang-cl --target=i686-pc-windows-msvc /c /nologo /std:c++14 /J /FIsrc\Game\precompiled.h /DNOASM ^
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
renderer, DirectSound and DirectInput (tried under wine into a game, 2026-12-01). `--link --opt` compiles at clang's
`-O2` (the default is `-O0`, for a debugger) into `build\modern-opt\` (#4714: played into the world on D3D9, OpenGL and
Vulkan): the 32-bit release. The resources are `src\Game\win\gta_sa.rc` compiled by `deps\`'s VC7 `rc.exe`
(`build\rsrc\gta_sa.res`: the device selection dialog with the renderer's list, #4686). `lld-link` is the devenv's,
or LLVM's Windows installer's `lld-link.exe`, or `--lld-link PATH` / `GTASA_LLD_LINK`. `tools/modernlink.py` has the
details:

- **Objects.** clang's objects of every file of `src/`, in their names' order (the order doesn't matter; HASP4, the
  original's dongle code that nothing calls, isn't linked). libjpeg 6b, libpng 1.0.12 and zlib 1.1.3 are compiled by
  clang from `thirdparty/` (their original releases, #2745, with `thirdparty/patches/` applied:
  `thirdparty/prepared/`'s copies), each into an archive, so only what the game uses is linked.
- **The C runtime is VC7's** `LIBCMT.LIB` and `LIBCPMT.LIB` (with `OLDNAMES.LIB`), as in the cl 13 link: everything
  clang's objects take from a runtime is there, given `modern.py`'s C++ flags (no thread-safe statics, no sized
  delete, no exceptions or RTTI), and `src/` is written against VC7's headers. A modern CRT (the UCRT and MSVC's STL)
  would need every file compiled against its headers instead, which only the x64 build tries (#4473, #4559), and a
  download this build doesn't need. `wincrt0.obj` is taken out of LIBCMT and given first, as lld-link would otherwise
  take `crt0.obj` for `__amsg_exit` before it looks for the entry point.
- **Libraries.** The Platform SDK's, DirectX 9's, Ogg Vorbis's and EAX's import libraries (`IMPORT_LIBRARIES`),
  `d3dx9.lib`, `dinput8.lib`, QuickTime's, the GUID libraries, and VC7's `DELAYIMP.LIB` for `/DELAYLOAD` of d3d9,
  DINPUT8, DSOUND and DDRAW, all from `deps\`. lld-link writes the import tables itself, as LINK does.
- **Names.** Every name an object asks for is defined in `src/`: one nothing defines is an error.
- **Flags.** The original's, without its layout: no `/FIXED` or `/FILEALIGN`, so the image can be relocated;
  `/DEBUG` with `build\modern\gta_sa.pdb` from clang's CodeView (`-g -gcodeview`), for a native debugger;
  `/SAFESEH:NO`, as VC7's objects have no safe-handler tables.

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
  `osw.cpp` selects the saved renderer before RenderWare starts, as a driver registers its plugins in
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
are `deps\`'s (VC7's, its Platform SDK's, DirectX 9's), the C runtime is VC7's LIBCMT, and `deps\`'s RC runs
natively. Windows matches header names without case itself, so there's no VFS overlay. It needs:

- **Python for Windows** and **`deps\`**.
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
py -3 tools\modern.py --link             & rem build\modern\gta_sa.exe, -O0, and its PDB
py -3 tools\modern.py --link --opt       & rem build\modern-opt\gta_sa.exe, -O2
```

Visual Studio's own debugger reads lld-link's PDB: open the exe as a project of its own (File, Open, Project/Solution,
`build\modern\gta_sa.exe`), set its working directory to `deps\game` and start it (#4713's win4 debugged it that way
through the IDE projects' former Modern configuration). The first lines `modern.py` prints say which renderers the exe
got and why one is missing.

### For x86-64: `--x64` (#4421)

`python3 tools/modern.py --x64` compiles the same files for 64-bit Windows (`--target=x86_64-pc-windows-msvc`) into
`build\modern-x64\`. It turns on clang's 64-bit warnings (a pointer cast to or from a narrower integer, a 64-bit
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

With VC7's C++ headers (the default for the `.cpp` files) every file compiles too since #4835: the one that didn't,
`CustomCarEnvMapPipeline.cpp`'s 64-bit `static_assert(offsetof(...))`, takes clang's `__builtin_offsetof` under
`__clang__` (VC7's `offsetof` is a `reinterpret_cast`, which clang won't take as a constant), so cl 13's input is
unchanged. These objects are an inventory, not linked: the 64-bit exe is `--link --x64`'s, below, which compiles
against MSVC's own headers.

No build has assembly (#4472): there's no `__asm` left that a build compiles, and nothing assembles MASM. cpuext.c's
and osw.cpp's cpuid and rdtsc, and d3d9device.c's MXCSR, are compiler intrinsics
(`src/RenderWare/driver/common/portcpu.h`: MSVC's `<intrin.h>`, or gcc's and clang's `<cpuid.h>` and builtins);
d3d9device.c gives RenderWare its own C matrix and vector multiplies (bamatrix.c, bavector.c) in place of the
original's three `.asm` files and ssematml.c, skin2's D3D9 node blends with skind3d9generic.c's C in place of ssematbl.c, and the x87
precision control and osw.cpp's code-range check are left out. ssematml.c, ssematbl.c and x86matbl.c's
`_rpSkinIntelx86MatrixBlend` compile to nothing there. `--x64` also defines `RWINT32FROMFLOAT`, the SDK's switch for
rwplcore.h's `int32fromreal` (an x87 `fistp`): its C cast instead.

#### The 64-bit exe: `--link --x64` (#4835)

`python3 tools/modern.py --link --x64` builds `build\modern-x64-link\gta_sa.exe`, the game for 64-bit Windows built by
clang and linked by `lld-link`, with the three renderers of the 32-bit clang exe (D3D9, OpenGL, Vulkan) in the same
selection dialog. It's the IDE's [Normal x64](#x64-4835) built with LLVM instead of MSVC's compiler: `tools/modernx64.py`
reads `ide\vs2025`'s `Normal|x64` with `tools/project.py` and compiles each of its units (the game, RenderWare, zlib,
libpng, libjpeg, libogg, libvorbis, and the Linux port's OpenAL Soft DirectSound and FFmpeg user tracks) with that
project's defines, include folders, forced include and `/J`, against the configuration's `IncludePath`: clang's own
headers (its intrinsics'), MSVC's include folder, the Windows SDK's `ucrt`, `um` and `shared`, then `deps\`'s DirectX
9.0b and Platform SDK headers, as MSBuild orders them. C++ is C++14 with exceptions and RTTI, MSVC's defaults.
`--opt` compiles at `-O2` into `build\modern-x64-opt\`.

- **Link.** MSVC's static x64 C runtime (`libcmt`, `libcpmt`, `libvcruntime`, the UCRT's `libucrt`: the project's
  `MultiThreaded`), the Windows SDK's x64 import libraries, and the project's own `AdditionalDependencies` from its
  `AdditionalLibraryDirectories`: `d3dx9.lib` from `Microsoft.DXSDK.D3DX`, OpenAL Soft's and FFmpeg's win64 import
  libraries (`deps\dxsdk-d3dx`, `deps\openal-soft`, `deps\ffmpeg-win64`), `d3d9`, `dinput8`, `dxguid`, `strmiids`,
  `winmm`, `ws2_32`, with `/DELAYLOAD` of `d3d9.dll` and `dinput8.dll`. No `ddraw.lib`: x64 takes `DirectDrawCreateEx`
  from `DDRAW.DLL` at run time (#4900). The resources are the 32-bit clang exe's `.res`. The DLLs the project copies
  next to its exe (`D3DX9_43.dll`, `OpenAL32.dll`, FFmpeg's four) are copied next to this one. The link warns that
  `EAXDirectSoundCreate8` is defined in the exe (LNK4217), as Normal's does; from a copy without MSVC's `.pdb` files
  it also warns of each library object's missing debug information (70 more).
- **The renderers.** `modernrender.py` builds RWMBR's set and the dispatcher for x86-64 too: C names without the
  underscore, 8-byte slots, and a `rip`-relative jump through them. The Linux port's pointer-width tests that only
  knew LP64 (`arch64define.h`'s `u_native`, the car env map plugin's 24-byte DFF data) take `_WIN64` as well.
- **MSVC and the SDK.** `--msvc` (or `GTASA_MSVC`) names MSVC's toolset folder, `VC\Tools\MSVC\<version>`, and
  `--winsdk` (or `GTASA_WINSDK`) the Windows SDK's, `Windows Kits\10` (its newest version with x64 libraries, or
  `--winsdk-version`). On Windows they're found when not given, from a Developer Command Prompt's
  `VCToolsInstallDir`, `WindowsSdkDir` and `WindowsSDKVersion`, else Visual Studio's `vswhere` and the SDK's registry
  key. Elsewhere they're given, as a copy of those two folders: only MSVC's `include` and `lib\x64` and the SDK's
  `Include\<version>\{ucrt,um,shared}` and `Lib\<version>\{ucrt,um}\x64` are read (about 400 MB). Headers are
  matched without case through `modern.py`'s VFS overlay, libraries through a folder of lower-case links.

```sh
python3 tools/modern.py --link --x64 --msvc ~/msvc/14.52.37025 --winsdk ~/winsdk     # a copy of the two folders
```

```bat
py -3 tools\modern.py --link --x64          & rem Visual Studio 2022 or later and a Windows 10/11 SDK, found by themselves
```

Built on Windows (the user's laptop, LLVM 23.1.7's installer, Python for Windows, no Developer Command Prompt): MSVC
14.52.37025 found by `vswhere` (Visual Studio 2026), SDK 10.0.26100.0 by its registry key, glslc from
`GTASA_GLSLC`; 555 files, all three renderers, linked with 1 warning. Played on the laptop (2026-12-03, the same
MSVC and SDK copied to Linux and linked there with clang and `lld-link` 21, the scene hook applied in a scratch copy
only): the main menu and Grove Street at noon on each renderer,
on the GTX 1050 (D3D9 98.5 fps, OpenGL 85.3, Vulkan 83.1: OpenGL 4.6 and Vulkan 1.4 on the NVIDIA driver) and on the
HD 630 (renamed, so that NVIDIA's profile leaves it there: D3D9 96.9 fps, OpenGL 81.0, Vulkan 85.3), with OpenAL Soft's "EAX on EFX". Saves load both ways with the 32-bit clang exe: a save of
the x64 exe loaded in the Win32 one, and the Win32 one's in the x64 one, each at the saved place, clock and money.

## What it needs

Visual Studio (the C++ workload with its MSVC build tools, and a Windows 10 or 11 SDK) and **`deps\`** for the SDKs'
headers and Win32's libraries (RenderWare's SDK headers, DirectX 9.0b, VS.NET 2002's Platform SDK headers, EAX, Ogg
Vorbis, QuickTime 6, the Windows Media Format 9 SDK's headers), and for x64 the D3DX9 package, OpenAL Soft and FFmpeg
(all in the public toolchain zip, the README's [Getting started](../README.md#getting-started)). Nothing else: no
Python, no LLVM, no game files.

## Keeping them current

`vs2025\`'s projects are kept by hand, in Visual Studio or a text editor: `gtasa.vcxproj` (the game),
`renderware.vcxproj`, `zlib.vcxproj`, `libpng.vcxproj`, `libjpeg.vcxproj`, `libogg.vcxproj` and `libvorbis.vcxproj`,
with their `.filters`. **To add a file**, add it to its project in Visual Studio 2022 or 2026 (Add > Existing Item, in
the folder's filter) or write its item into the `.vcxproj` and `.filters` by hand: it gets the project's definitions.
The 32-bit clang exe and the Linux and macOS port find `src/`'s files themselves (every `.cpp` and `.c`), so a file
missing from the projects only breaks the IDE's build and `modern.py --link --x64`'s.
