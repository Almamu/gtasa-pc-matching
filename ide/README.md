# IDE projects

Visual Studio solutions for building the game from the IDE (ROADMAP.md, Phase 3; #3740, #3739, #4839). Each has two
configurations (the user's, 2026-12-02):

- **Matching** (Win32 only: there's no 64-bit original): the original's tools from `deps\` (cl 13 for the game, VC6
  SP5 for RenderWare, ML 7 and VS.NET 2002's LINK 7.0) make the compact and normal exes the repository is held to.
  In vs2025 and vs2010 MSBuild runs those tools itself, in parallel
  ([below](#vs2025-and-vs2010-msbuild-runs-the-original-tools-4821)), with Python only for the SecuROM pass; vs2005
  runs the repository's Python build (`ide\ide.cmd` → `tools\ide.py`), as VCBuild has no MSBuild targets.
- **Normal** (**Win32** and **x64**): the game built by the IDE's own compiler, as any Visual Studio project is: the
  source files, include folders, defines and libraries are in the project files, and Visual Studio compiles and links
  them itself. No Python, no build events, no custom build steps, nothing generated at build time. Build, get
  `gta_sa.exe`, debug it with its PDB.

| Folder | Open | For | Matching | Normal |
|---|---|---|---|---|
| `vs2025/` | `gtasa.sln` (`.vcxproj` projects) | Visual Studio 2012 and later: 2017, 2019, 2022, 2026 | MSBuild targets running deps\'s tools (`ide\matching.targets`) | the installed Visual Studio's own toolset and newest Windows 10/11 SDK |
| `vs2010/` | `gtasa.sln` (`.vcxproj`, ToolsVersion 4.0) | Visual Studio 2010 | the same `ide\matching.targets` | VC10 (`v100`) |
| `vs2005/` | `gtasa.sln` (`.vcproj` 8.00) | Visual Studio 2005 (and 2008, which converts it) | NMake project | VC8 |
| `vs2002/` | `gtasa.sln` (`.vcproj` 7.00) | VS.NET 2002 | native: VS.NET 2002 builds it with its own cl 13 and LINK 7.0 ([below](#vsnet-2002-vs2002-3739)) | none ([why](#vsnet-2002-vs2002-3739)) |

The clang build of `tools/modern.py` (with its OpenGL and Vulkan renderers) is a command-line tool, not an IDE
configuration: [A modern compiler](#a-modern-compiler-3741).

## Matching

### vs2025 and vs2010: MSBuild runs the original tools (#4821)

vs2025's and vs2010's Matching (Win32) is MSBuild's own build of the original tools, no NMake and no build.py: both
`gtasa.vcxproj` import `ide\matching.targets` in Matching only, after the C++ targets, so its `Build`, `Rebuild` and
`Clean` take the place of the Makefile project's. It's one file for both, as it uses nothing MSBuild 4.0 (VS2010's)
doesn't have (property functions, `[MSBuild]::Modulo`, `$(MSBuildNodeCount)`, Exec's `EnvironmentVariables`, item
groups in targets), and it builds on its own too: `msbuild -m ide\matching.targets`. `tools/gen-ide.py` writes it, from the checked-in response files
(`link\gta_sa.rsp`, #4816, and `link\lib\*.rsp`, #4817), build.py's lists and `config\libraries.csv`, so the three
can't disagree (`gen-ide.py --check` fails when it's stale, as when a response file or a precompiled-header list
changes). Each step is a target with inputs and outputs, so a build redoes only what's out of date:

| Target | Runs | Into |
|---|---|---|
| `GtasaPchJob` (`GtasaPch` items) | cl 13 `/Yc` of each precompiled header's unit: `src\Game\win\event.cpp` for `precompiled.h` (its object too), `vs2002\precompiled_*.cpp` for C's and for the other headers | `build\pch\gtasa*.pch` |
| `GtasaPlainJob` (`GtasaPlain` items) | ML 7 (`/c /coff /Cp`) of asm\'s two files (HASP4's code and data) and RenderWare's three `.asm`; libjpeg (cl 13, from `ide\jpeg-6b`), libpng and zlib (VC6, from `ide\libpng-1.0.12` and `thirdparty\zlib-1.1.3`) a file at a time with `config\libraries.csv`'s flags, as `tools/libsource.py` compiles them | `build\obj\`, `build\link7\asm\`, `build\link7\libjpeg\` ... |
| `GtasaUnitJob` (`GtasaUnit` items) | every unit of the response files with build.py's command: cl 13 with `/O2 /Gy /GX /MT /J` and its precompiled header (`/FI` and `/Yu` of `precompiled.h` or of its list's header, none for `NO_PCH_UNITS`), VC6 with `/O2 /Gy /GX /MT /G5 /Ob2` for RenderWare | `build\src\<stem>.obj`, build.py's names |
| `GtasaResources` | RC of `src\Game\win\gta_sa.rc` | `build\rsrc\gta_sa.res` |
| `GtasaArchives` | LIB of each `link\lib\*.rsp`, in `build\link7` | RenderWare's 14 archives |
| `GtasaLink` | LINK 7.0 of `link\gta_sa.rsp`, in `build\link7`; copied as `build\gta_sa_normal.exe`, the normal exe (LINK's own, #4822) | `build\link7\gta_sa.exe` and its map |
| `GtasaPatcher` | cl 13 and LINK 7.0 of `tools\postlink\postlink.c` (#4822) with `tools/postlink.py`'s flags (`PATCHER_CL_FLAGS`, `PATCHER_LINK_FLAGS`) | `build\postlink\postlink.exe` |
| `GtasaCompact` | the patcher over LINK's exe (the dump's IAT, the delay-load names' padding, the debug records, the game's headers, the file's end, from `config\postlink\` and `config\pe-header.bin`), then the SecuROM pass, `tools\securom.py --apply` (the build's one Python step: `GTASA_PYTHON` if set, else the `py` launcher, else `python`), which sizes cl's code from `build\src`'s objects | `build\gta_sa.exe`, held to `config\gta_sa.sha256` |

**Parallel compiles.** cl 13 has no `/MP`, and one `Exec` waits for its command, so the three compile targets run as
jobs: `GtasaCompiles` builds `ide\matching.targets` again with MSBuild's task, `BuildInParallel`, once per job (a
project instance each, its job number a global property), and each job compiles every `GtasaJobs`-th item by the
item's `Index`, each item with its own inputs and outputs as before. There are two waves, each one MSBuild task: the
precompiled headers, asm/ and the libraries first, then the units, so no unit starts before the header it uses
(`/Yu` of a `.pch` that's being written fails). `GtasaJobs` is MSBuild's node count, `$(MSBuildNodeCount)`, at most
64: `msbuild -m` (or `-m:N`) on the command line, and in Visual Studio its "maximum number of parallel project
builds" (Tools > Options > Projects and Solutions > Build And Run), the processor count by default; without `-m` it's
1 and the build runs as one job, as before. `/p:GtasaJobs=N` sets it outright (16 on the 8-thread laptop below was no
faster than 8).
The system headers and libraries are `deps\`'s (`INCLUDE` and `LIB` as `tools/vc7.py` sets them), never the installed
Visual Studio's. Every header of `src\` is an input of every compile, as nothing says which unit includes which: a
header change recompiles the game (37 s at 8 jobs on the laptop below), a source change only its unit, the archive
it's in, the link and the passes (6 s), and a build with nothing changed takes 2 to 4 s. MSBuild's own CL task isn't used:
it gives cl options cl 13 doesn't have (`/FS`, `/Zc:inline`, `/diagnostics`, `/errorReport`) in a UTF-16 response
file. Clean removes `build\src`, `build\pch`, `build\rsrc`, `build\postlink`, `build\link7`, asm/'s two objects
and the two exes. cl's, ML's, LIB's and LINK's messages reach the error list as MSBuild errors and warnings; a compact
exe that isn't `config\gta_sa.sha256`'s fails the build with securom.py's message.

`ide\libpng-1.0.12\` is libpng as RenderWare compiles it (`thirdparty\libpng-1.0.12` with
`thirdparty\patches\libpng-1.0.12` applied, `libsource.prepared`), written by gen-ide.py as `ide\jpeg-6b\` is: its
`.c` files have to be next to the changed `png.h`, as cl looks in a file's own folder first.

Tried (lk7, 2026-12-03) with Visual Studio 2026's MSBuild (18.12) on the user's Windows 11 laptop:
`MSBuild ide\vs2025\gtasa.vcxproj /p:Configuration=Matching /p:Platform=Win32` from nothing built in 2 min 6 s, 0
errors, and `build\gta_sa.exe` is `23343eaa...`, the compact exe. Every object (470 units, asm\'s 2, RenderWare's 3
`.asm`, libjpeg's 36, libpng's 14, zlib's 11) and RenderWare's 14 archives are the same as `tools\build.py`'s on
the same machine but for what cl writes about the compile (the time stamp, the object's and source's paths in
`.debug$S`, RenderWare's `#pragma comment(user)` dates, the `.file` record); the normal exe differs from build.py's
only in LINK's time stamps and PDB GUID (18 bytes). The same command lines run under wine on Linux by a prototype
NMake makefile gave the same objects and the compact exe too.

Tried in parallel (lk9, 2026-12-03, same laptop, i7 with 8 threads, Visual Studio 2026's MSBuild 18.12), every run
ending in `build\gta_sa.exe` `23343eaa...`:

| Run | Time |
|---|---|
| from nothing, one job (`msbuild ide\matching.targets -m:1`) | 122.5 s |
| from nothing, 8 jobs (`-m`): `ide\matching.targets`, `vs2025\gtasa.vcxproj`, `/p:GtasaJobs=16` | 45.8 s, 39.2 s, 40.8 s |
| from nothing, `devenv ide\vs2010\gtasa.sln /build "Matching\|Win32"` (the IDE's own parallel builds) | 45.6 s |
| from nothing, .NET Framework 4's MSBuild (`C:\Windows\Microsoft.NET\Framework\v4.0.30319`, VS2010's engine) `/m` | 42.5 s |
| nothing changed (`-m`; vs2025, vs2010 projects; Framework MSBuild) | 2.3 s; 4.2 s, 4.2 s; 4.7 s |
| one `.cpp` touched (`Timer.cpp`): its unit, `GtasaArchives`' check, the link, the patcher, the SecuROM pass | 6.0 s |
| one header touched (`Timer.h`): every unit again | 37.2 s |

About 2.7 times faster from nothing; the objects of the parallel build (470 units, asm\'s 2, RenderWare's 3 `.asm`,
libjpeg's 36, libpng's 14, zlib's 11) are `tools\build.py`'s on the same machine but for the time stamp, `.debug$S`
and the `.file` record (and so the symbol indexes in relocations and weak externals), and a compile error stops the
build with cl's message, as one job did. `tools\build.py` itself took 78 s there.
### vs2005

VS2005's projects are VCBuild's `.vcproj`, which can't import MSBuild targets, so its Matching stays the Makefile
project that runs the Python build: `ide\ide.cmd build Matching` (Build in the IDE; Rebuild and Clean too) is `tools\ide.py build Matching`, which is
`tools\build.py`: the matching build, every file of `src\` compiled by `deps\`'s cl 13 and VC6 and linked by LINK
7.0 (#3736; build.py's own link since #4477, `--link7` before), then the post-build step for the compact exe (the patcher and the SecuROM pass, [below](#the-post-build-step)). It gives
`build\gta_sa.exe`, the compact exe (`config/gta_sa.sha256`, the SecuROM pass over every dual and equivalent
function), and `build\gta_sa_normal.exe`, LINK's own link with no pass, unchecked (#4822), and the debugger starts
`build\gta_sa.exe`. GNU ld (MSYS2) isn't needed.

If LINK 7.0's link doesn't match (a function out of its place, #3750), the build ends in `doesn't match`, with an
error on each function's source file that isn't in its place. `tools/build.py` from a command line is the build the
repository's gates use, the same link.

- **Errors.** cl's, ML's and LINK's messages are passed through whole (`GTASA_FULL_OUTPUT`), and they're already in
  the `file(line) : error C2065: ...` form the error list reads. What the build itself reports is put in that form:
  `GTASA0001` an executable that doesn't match, `GTASA0002` a function whose bytes differ (double-click goes to its
  file), `GTASA0004` any other failure, `GTASA0006` and `0008` a missing prerequisite (`deps\`, `capstone`).
  `GTASA0005` (build.py's objects missing for VS.NET 2002's old link step) went with that step (#4821).
- **Clean** removes what the build wrote (the executables, maps, objects, LINK's output), but not the compile cache in
  `build\compiled`, which is keyed by content and can't be stale, so **Rebuild** only recompiles what changed. Delete
  `build\` for a build from nothing.
- **Debugging** starts `build\gta_sa.exe` with `deps\game` as its working directory (VS2010 and later; in VS2005 and
  VS.NET 2002 set it in the project's Debugging properties). There are no symbols, only the map.
- **IntelliSense** gets `src\`, the SDKs' headers in `deps\` and `src\Game\precompiled.h` as a forced include.

## Normal

The game as an ordinary Visual Studio solution of seven projects. `gtasa` is the game, an application; the others
are static libraries it links:

| Project | Files | Settings of its own |
|---|---|---|
| `gtasa` | every `.cpp` and `.c` of `src\Game\`, and `src\Game\win\gta_sa.rc` | `/J` (char unsigned, as the original's), `src\Game\precompiled.h` as a forced include of the `.cpp` files (no precompiled header: each file compiles by itself), libjpeg's own `jpeglib.h` (`GTASA_PORT_IJG_JPEGLIB`, with `XMD_H` so that `INT32` is the Windows SDK's) |
| `renderware` | every `.c` of `src\RenderWare\` (the two `stdkey.c` get objects of their own names) | |
| `libjpeg` | `ide\jpeg-6b\`: libjpeg 6b as the game compiles it | C++ and `/J`, as the game's (config/libraries.csv) |
| `libpng` | `thirdparty\libpng-1.0.12\`, the release's own files | config/libraries.csv's defines (`PNG_USER_MEM_SUPPORTED`, `PNG_NO_STDIO`, `PNG_NO_PROGRESSIVE_READ`, `PNG_NO_WRITE_tIME`) |
| `zlib` | `thirdparty\zlib-1.1.3\` | |
| `libogg` | `thirdparty\libogg-1.3.6\`, Xiph's release (#4835) | |
| `libvorbis` | `thirdparty\libvorbis-1.3.7\`: the decoder and `vorbisfile` (#4835) | |

Every file gets `NONMATCHING` (every function's draft) and `GTA_PORT`, the switch `src\` uses for what a port changes
and no matching build defines: RenderWare's C matrix and vector maths in place of its three `.asm` files (so nothing
needs MASM), the processor queries (cpuid, rdtsc, MXCSR) as the compiler's intrinsics (`portcpu.h`), the 64-bit
fixes the Linux port made, and the ports' small forms for what a modern compiler builds differently. It also gets
`GTA_FIXES` (user, 2026-12-02), the fixes of PC's own bugs that the Linux and macOS ports have by default
([docs/decompiling.md](../docs/decompiling.md#fixes-gta_fixes): the MP3 player's stalls, the audio bank loader's
race, the loading screen's splashes, the rain's frame rate, a line of sight to NaN...), with PC's code in each `#else`
for whoever wants PC's behaviour, bugs included (take `GTA_FIXES` out of the projects' defines). x64 adds
`NOASM` and `RWINT32FROMFLOAT` (RenderWare's headers' own switches for their x87 assembly), and `GTASA_PORT_NO_EAX`
and `GTASA_PORT_NO_QUICKTIME` for the two SDKs that have no 64-bit library ([x64](#x64-4835)).
`_CRT_SECURE_NO_WARNINGS`, `_CRT_NONSTDC_NO_WARNINGS` and `_WINSOCK_DEPRECATED_NO_WARNINGS` keep the C runtime's and
Winsock's old names quiet.
It's compiled at `/O2` with `/MT` (the static C runtime: the exe needs no redistributable) and a PDB (`/Zi`, `/DEBUG`),
warning level 1, `/permissive` (cl 13's C++), no `/sdl`. The exe goes to `build\ide\<folder>\<platform>\gta_sa.exe`
(`build\ide\vs2025\Win32\gta_sa.exe`), with its PDB, the libraries and the objects beside it; the debugger starts it in
`deps\game`.

What the matching build has that Normal leaves out, and why it doesn't need it:

- **`asm\`**: HASP4's code and data (`asm\text`, `asm\text_ha`) are copy protection nothing in `src\` calls; the
  leaves of `asm\data` and `asm\rdata` are padding with no names; `asm\securom` is the SecuROM pass's (the compact
  exe's). None of it is linked.
- **`config\`**: Normal is laid out by its linker, so nothing of the original's addresses or imports tables is
  used. Every name is defined in `src\` under the name its users ask for, as LINK 7.0's link needs (#4819, #4834;
  `config\aliases\` went with #4873).
- **The post-build step** (the patcher's IAT, debug records and header, the SecuROM pass): the original's bytes, which Normal isn't.
- **Precompiled headers**: the matching build's twenty are for the original's symbol order; Normal compiles each file
  with `precompiled.h` forced in front of it, as `tools/modern.py` does.
- **The renderers**: Normal has PC's D3D9 renderer only. OpenGL and Vulkan (`modern.py --link`, #4688) define the same
  names as RenderWare's D3D9 driver, and their copies are told apart by renaming every symbol of a set with
  `llvm-objcopy` (`tools/modernrender.py`), which a plain project can't do; a renderer selection in plain C++ would
  mean prefixing the drivers' names in `src\` and `port\` themselves.

libjpeg is the one library compiled from a copy: the game's libjpeg 6b isn't the release's, as it hands libjpeg four
bytes a pixel (`jmorecfg.h`'s `RGB_PIXELSIZE` 4) and has only the members the game links (`thirdparty\jpeg-6b\` has no
others, so the release's options would ask for ones that aren't there). `tools/libsource.py` applies those changes
(`thirdparty\patches\jpeg-6b\`) in memory for the matching build; `ide\jpeg-6b\` is what it gives, written by
`tools/gen-ide.py` and committed, so that the IDE runs nothing to make it (`gen-ide.py --check` keeps it current; a
`jmorecfg.h` of its own beside `thirdparty\jpeg-6b\`'s files wouldn't do, as `jpeglib.h` includes the one in its own
folder first). libpng's changes (`thirdparty\patches\libpng-1.0.12\`) are RenderWare's x87 float-to-int conversions,
which give what the release's casts give, so Normal compiles the release's files.

The headers and libraries:

| What | Win32 | x64 |
|---|---|---|
| C runtime, C++ library, Windows | the IDE's own and its Windows SDK's | the same |
| RenderWare's SDK headers | `deps\` (ahead of the SDK's) | the same |
| DirectX 9 (`d3d9.h`, `dinput.h`, `dsound.h`, `ddraw.h`, `d3dx9*.h`) | the Windows SDK's where it has them; DirectX 9.0b's (`deps\dx90bsdk`) after the SDK's for `d3dx9*.h` and what an older SDK lacks; its `d3dx9.lib`, a static library no newer SDK has. Ahead of the SDK's, 9.0b's `basetsd.h` would hide the one the SDK's `winnt.h` needs | headers the same; `d3dx9.lib` from Microsoft's `Microsoft.DXSDK.D3DX` package (`deps\dxsdk-d3dx`, the June 2010 SDK's D3DX9), the import library of `d3dx9_43.dll`, which vs2025 copies next to the exe (a Copy file item: elsewhere put it there or in the game's folder by hand) |
| `<prerelease/dsound.h>`, `dinput.h`, `ddraw.h`, `evcode.h` (the DirectX 8 headers the game's files name) | VS.NET 2002's Platform SDK (`deps\vc7\PLATFORMSDK\Include`), after the SDK's | the same |
| Ogg Vorbis | the solution's `libogg` and `libvorbis` (`thirdparty\`), static | the same |
| EAX (`eax.lib`, `deps\eax40`'s `eax.h`) | vs2025: **OpenAL Soft** (`deps\openal-soft`), [below](#eax-and-quicktime-on-openal-soft-and-ffmpeg-vs2025-4835); vs2010, vs2005: `deps\eax-unified` | vs2025: **OpenAL Soft**, the same; vs2010, vs2005: **none**: `DirectSoundCreate8`, as a card without EAX (`GTASA_PORT_NO_EAX`) |
| QuickTime (`qtmlClient.lib`), user tracks' AAC/MP4 decoder | the QuickTime 6 SDK's in `deps\` (QuickTime for Windows has to be installed to play them) | vs2025: **FFmpeg** (`deps\ffmpeg-win64`), [below](#eax-and-quicktime-on-openal-soft-and-ffmpeg-vs2025-4835); vs2010, vs2005: **none**: as a PC without QuickTime (`GTASA_PORT_NO_QUICKTIME`); QuickTime never had a 64-bit library |
| Windows Media (`wmvcore.dll`) | loaded at run time by `LoadLibrary`; `deps\wmfsdk9`'s headers | the same |
| `legacy_stdio_definitions.lib` | vs2025 only: MSVC 2015 and later keep the old `sprintf` family there, which `d3dx9.lib` and `qtmlClient.lib` call | |

`d3d9.dll`, `dinput8.dll`, `dsound.dll` and `ddraw.dll` are loaded when first called (`/DELAYLOAD`), as in the original
(vs2025 doesn't link `dsound.dll`: its DirectSound is OpenAL Soft's).
Visual Studio 2017 and later need the C++ workload with its MSVC build tools and a Windows 10 or 11 SDK.

### What builds where (2026-12-02, #4839)

| Solution, platform | Built with | Result |
|---|---|---|
| vs2025, Normal Win32 | Visual Studio 2026 (18.12, MSVC 14.52, Windows SDK 10.0.26100) | **builds and plays** with #4834 (open, #4819) merged, which makes five declarations agree with their definitions (until it lands, the link misses those five names): 0 errors, about 550 warnings (C4838 narrowing in braces, C5287 enums compared across types, ...); the exe, with the scene hook, reached the world (Grove Street at noon, 106 fps on the HD 630) |
| vs2025, Normal x64 | the same | **builds and plays** (#4835, with #4834 merged): 0 errors, no pointer truncation (C4311); the exe, with the scene hook, reached the main menu (through the intro's movies too, which ran their length as Win32's did) and Grove Street on the GTX 1050 (108 fps) and the HD 630 (103 fps), and its saves and the Win32 exe's load in each other: [x64](#x64-4835) |
| vs2010, Normal Win32 | Visual Studio 2026 with `/p:PlatformToolset=v145` (VS2010 itself isn't available) | compiles; the link wants `legacy_stdio_definitions.lib`, which VC10's own C runtime doesn't need, so the projects are right for VS2010 but untried with VC10 |
| vs2010, Normal Win32 | VC10 itself (`deps\vc10`'s cl 16 and LINK under wine, VS.NET 2002's Platform SDK standing in for VS2010's Windows SDK 7.0A) | all 531 files compile; the link misses only `EncodePointer` and `DecodePointer`, which VC10's LIBCMT takes from SDK 7.0A's `kernel32.lib` (the 2002 stand-in's is older) |
| vs2010, Normal Win32, `GTA_FIXES` | VC10 under wine, as above (ide4, #4835) | all 554 files compile with `GTA_FIXES` defined |
| vs2005 | not tried (Visual Studio 2005 isn't available, nor VC8 in `deps\`; Visual Studio 2026 doesn't load `.vcproj` files) | |
| vs2025, vs2010, Matching | Visual Studio 2026's MSBuild (18.12, lk7 and lk9, #4821), `devenv /build`, and .NET Framework 4's MSBuild on `ide\matching.targets` | `matching.targets`: **matches** (`build\gta_sa.exe` is `config/gta_sa.sha256`'s), its objects build.py's, in parallel, [above](#vs2025-and-vs2010-msbuild-runs-the-original-tools-4821); VS2010 itself isn't available; before it (win4, #4838) the Makefile project ran `build.py --link7` from `msbuild` and `devenv /build` |
| vs2005, Matching | `ide.py build Matching` | `build.py`, which matches since #4477 |

### x64 (#4835)

Normal x64 builds and plays (Visual Studio 2026, the user's laptop, 2026-12-02, with #4834 merged). What it takes in
place of the 32-bit libraries:

- **D3DX9**: RenderWare's D3D9 driver calls `D3DXAssembleShader` (its vertex shaders are assembled from text at run
  time) and six of D3DX's matrix and vector functions. x64 links `d3dx9.lib` from Microsoft's `Microsoft.DXSDK.D3DX`
  package (`deps\dxsdk-d3dx`, fetched from nuget.org by `tools/fetch-deps.py`), the import library of
  `d3dx9_43.dll`. The game's files include DirectX 9.0b's D3DX headers by their path, and what they call is declared
  the same in both. `d3dx9_43.dll` isn't part of Windows: vs2025 copies it next to `gta_sa.exe`; for vs2010 and
  vs2005, or to run the exe from the game's folder, copy `deps\dxsdk-d3dx\build\native\release\bin\x64\D3DX9_43.dll`
  there.
- **Ogg Vorbis**: `libogg` 1.3.6 and `libvorbis` 1.3.7 from Xiph's releases, projects of the solution, static, for
  both platforms (Win32 too, which no longer needs `vorbisFile.dll`).
- **EAX** (vs2010, vs2005; vs2025's is OpenAL Soft's, [below](#eax-and-quicktime-on-openal-soft-and-ffmpeg-vs2025-4835)):
  Creative's `EAX.DLL` has no 64-bit build. With `GTASA_PORT_NO_EAX` (`AEAudioHardwarePC.cpp`) the device
  is DirectSound's own (`DirectSoundCreate8`), as on a sound card without EAX: `InitialiseEAX`'s property sets fail
  and the game plays without its reverb, as PC does there (on Windows Vista and later, without Creative's ALchemy,
  that's every card).
- **QuickTime** (vs2010, vs2005; vs2025's is FFmpeg's): no 64-bit library either. With `GTASA_PORT_NO_QUICKTIME` (`AudioFileQT.cpp`) `loadQuickTime` is
  false, as on a PC without QuickTime: the user track player plays `.mp3` and `.wma` through Windows Media
  (`wmvcore.dll`, which 64-bit Windows has) and `.ogg` and `.wav` with its own decoders; `.aac`, `.m4a` and `.mov`
  aren't played. The movies are DirectShow's (`osw.cpp`), which 64-bit Windows has, so they play.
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

## VS.NET 2002: `vs2002/` (#3739)

The native solution: VS.NET 2002 builds the matching exe itself, as the original's IDE did (#4821): its own cl
13.00.9466 compiles the game, LINK 7.0 links `link\gta_sa.rsp` and LIB makes RenderWare's archives from
`link\lib\*.rsp`, and the one Python step is the SecuROM pass. Nothing runs `build.py`, `link7.py` or `ide.py`. It
assumes VS.NET 2002 is installed. Open `vs2002\gtasa.sln`. It has **Matching** only, in five projects:

| Project | Type | Matching |
|---|---|---|
| `game` | Static library (`ConfigurationType="4"`) | Every game file of `src\Game\`, compiled by VS.NET 2002's cl with build.py's flags (`/O2 /Gy /GX /MT /J`), and the precompiled headers as build.py makes them: `src\Game\win\event.cpp` is the "Create Precompiled Header" file (build.py's `PCH_CREATOR`) and `precompiled_c.c` the C files' (build.py's `PCH_UNIT`), `/Yc` with no name, through their `#pragma hdrstop` right after the forced include `Game/precompiled.h`, every other file `/FI` and `/Yu` of it, but for build.py's other headers' units (each made from a unit gen-ide.py writes, `precompiled_*.cpp`) and `NO_PCH_UNITS` (#3750), each "Not Using Precompiled Headers" with `ForcedIncludeFiles="$(NoInherit)"`. `/X` and the include path give cl `deps\`'s headers in build.py's order, not the installed Visual Studio's directories. Each file's **Object File** is where `link\gta_sa.rsp` names it, `build\src\<build.py's stem>.obj` (a pre-build event makes the folder); the precompiled headers and the library itself (`game.lib`, which nothing links) go to `build\ide\vs2002\Matching` |
| `libjpeg` | Static library (`"4"`) | The game's libjpeg (`link\gta_sa.rsp` has its objects among the game's): the members of `ide\jpeg-6b\` the game links, compiled by VS.NET 2002's cl with `config/libraries.csv`'s flags (`/O2 /Gy /GX /MT /J /TP`, Compile As C++) into `build\link7\libjpeg\` |
| `renderware` | Utility (`"10"`) | What VS.NET 2002 can't take as its own compiler, a custom build step per file: every `.c` of `src\RenderWare\` that the archives have, by VC6 SP5's cl from `deps\vc6` with build.py's flags (`/O2 /Gy /GX /MT /G5 /Ob2`) into `build\src\`; its three `.asm` files by ML (`/c /coff /Cp`) into `build\link7\asm\`; libpng's and zlib's members (`rtpng.lib`'s) by VC6 with `config/libraries.csv`'s flags into `build\link7\libpng\` and `zlib\`. Then the project's custom build step, which VS.NET 2002 runs after its files' steps: `LIB.EXE @link\lib\<archive>.rsp` in `build\link7` for each of the 14 archives (`build\link7\archives\`, `rwcore.lib` a second time in `again\`), redone when a response file or an input is newer |
| `postlink` | Application (`"1"`) | `tools\postlink\postlink.c`, the compact exe's patcher (#4822), compiled by VS.NET 2002's cl 13 (`/O2 /W4 /ML`, deps' headers) and linked as a console program into `build\ide\vs2002\Matching\postlink.exe` |
| `gtasa` | Utility (`"10"`) | The exe. Its files' custom build steps: asm/'s two files (HASP4's code and the data at c9e000) by ML into `build\obj\`, and `src\Game\win\gta_sa.rc` by RC into `build\rsrc\gta_sa.res`. **The link**, the project's custom build step: `LINK.EXE @link\gta_sa.rsp` in `build\link7`, with deps' `LIB` folders, into `build\link7\gta_sa.exe` and its map, redone when the response file or any of its inputs is newer. **The post-build event**: LINK's exe copied as `build\gta_sa_normal.exe` (the normal exe, unchecked), the `postlink` project's patcher over it into `build\link7\gta_sa_compact.exe`, then `securom.py --apply` on that (Python as `ide.cmd` finds one: `GTASA_PYTHON`, else the `py` launcher, else `python`), copied as `build\gta_sa.exe`, the compact exe ([below](#the-post-build-step)) |

The solution builds `gtasa` after the other four. Every command a step runs is the one `ide\matching.targets` runs for
vs2010 and vs2025, from the same `matching_steps` of `tools/gen-ide.py`, so the two write the same files to the same
places; the difference is that VS.NET 2002 runs the game's and libjpeg's compiles itself, through its compiler tool.
The tools the steps run are `deps\`'s (`deps\vc6\BIN\CL.EXE`, and `deps\vc7\BIN`'s ML, RC, LIB and LINK, VS.NET
2002's own versions), by their path, so the installed Visual Studio's directories don't decide which; LINK's `LIB`
and RC's `INCLUDE` are set in the step to `deps\`'s folders.

**Why the link isn't VS.NET 2002's own linker tool (a `VCLinkerTool`).** VS.NET 2002 gives LINK its options in a
response file it writes (`link.exe @RSP...`), and LINK 7.0 doesn't read a response file named inside another
(`@gta_sa.rsp` there is `LNK1181: cannot open input file '@...'`, tried under wine); and `link\gta_sa.rsp`'s paths are
from `build\link7`, not the project's folder. A custom build step that runs `LINK.EXE @link\gta_sa.rsp` from
`build\link7` is the response file as it's checked in, with nothing derived from it. LIB's archives are the same.

**Verified under wine, not in VS.NET 2002** (journal 2026-12-03, lk12): VS.NET 2002 isn't installed anywhere here
(`deps\vsnet2002` is its installer; the Windows test laptop has Visual Studio 2015 and 2022, not 2002). A scratch
script read the five projects and ran what devenv runs, from an empty `build\`: each project's pre-build event, the
compiler tool's settings as VS.NET 2002's cl command lines (`/FD`, `/Fd`, `/Fo` of each file's Object File, the
`/Yc` units first, one file at a time) run by `deps\vc7`'s CL.EXE from `ide\vs2002`, the librarian and linker tools,
and every custom build step and build event as a batch file run by wine's `cmd` from the project's folder. The one
exception was the SecuROM pass's line, run by Linux's Python, as wine can't start a Linux program. `build\gta_sa.exe`
came out as the compact exe (sha256 `23343eaae1b8ec10...`), and `build\gta_sa_normal.exe` as build.py's but for LINK's
stamps (the timestamps and the PDB's GUID).

What's left for the maintainer on Windows with VS.NET 2002: loading the solution and the five projects (whether
`ConfigurationType="4"` is a static library and `"10"` a Utility project in 7.00: the samples confirm 0, 1, 2 and 10,
the wizards name typeStaticLibrary, 4 is VCProjectEngine's value for it); a file's Object File outside the
intermediate folder; the project-level custom build step running after the files' steps (MSDN's build order for
VS.NET 2002: pre-build event, files' custom build steps, compiler, librarian or linker, project's custom build step,
post-build event); multi-line custom build steps (`&#x0D;&#x0A;` between commands, as VS.NET 2002 writes them);
and the out-of-date checks (a custom build step on a file reruns when that file changes, not when a header it
includes does: Rebuild after changing a header of RenderWare's).

**No Normal in VS.NET 2002.** Normal needs no tool but the IDE's compiler and linker, and VS.NET 2002's cl 13 can't
compile `GTA_PORT`'s forms (`portcpu.h`'s intrinsics are `<intrin.h>`'s, which VC8 added); without `GTA_PORT`,
RenderWare's three `.asm` files need ML as a custom build step, as VS.NET 2002 has no MASM rule of its own. The
command-line non-matching build with VS.NET 2002's tools is `tools/link7.py --nonmatching`.

## The post-build step

What no linker gives the game's exe is two programs (#4822): **the patcher**, `tools/postlink/postlink.c`, a small C
program cl 13 builds from `deps\` (`build\postlink\postlink.exe`, which `tools/postlink.py` builds when it's missing or
its source changed; VS.NET 2002's `postlink` project builds it with its own cl 13, matching.targets with deps' cl 13), and **the SecuROM pass**,
`tools/securom.py`, the one Python post-build step (the user's ruling of 2026-12-02). `tools/postlink.py` runs the two in
turn on LINK 7.0's linked exe and its map (ld's too until #4478): `build.py` on each of its links, `link7.py --matching` on
LINK's. The IDEs' Matching runs the two programs without postlink.py: matching.targets' `GtasaCompact` target and
VS.NET 2002's gtasa post-build event, with the patcher their own build made. By hand, that's:

```bat
python tools\postlink.py <LINK's exe> <its /MAP> build\gta_sa.exe --objects <the game's object folder>
copy <LINK's exe> build\gta_sa_normal.exe
```

or, the first line as its two programs, `build\postlink\postlink.exe <LINK's exe> build\gta_sa.exe config` and then the
SecuROM pass on `build\gta_sa.exe` (postlink.py's `securom_pass`).

One link gives both exes. The first is the compact exe, held to `config/gta_sa.sha256`, and exits 1 if it isn't
that, so the IDE reports a failed build; the second is the normal one, LINK's link as it is, with no pass and no check
(the user's ruling of 2026-12-02, #4822). In order:

| Pass | Program | What it does | From |
|---|---|---|---|
| iat | patcher | writes the dump's IAT over the linker's, after checking that each slot that isn't the dump's value is what the linker writes for the import the dump has there | `config/postlink/iat.txt` |
| delay names | patcher | writes the delay-load hint/name table's two padding bytes the dump has over the linker's, the table found once in the link | `config/postlink/delay-names.txt` |
| debug records | patcher | zeroes LINK 7.0's /DEBUG records, the debug directory and the CodeView record, as the original's are | the link's debug directory |
| header | patcher | the game's headers; it warns if the link's section layout is different | `config/pe-header.bin` |
| truncate | patcher | ends the file where those headers say it ends | the game's headers |
| securom | `tools/securom.py` | SecuROM's re-encoding of the dual and equivalent functions, for the compact exe only | each function's address from LINK's map, and the size of its code from its object, which is why it takes `--objects` |

`config/postlink/`'s files are written once by `tools/postlink.py --regenerate` from `config/import-tables.csv`,
`config/libraries/imports-padding.csv` and the import libraries (imports.py), and checked in. `tools/postlink.py
--check [LINK's exe]` says whether they're up to date and whether the patcher's output is the Python passes' (iat.py,
fix-pe-header.py and postlink.py's own, which stay for that and for measurements) byte for byte.

A library member's object is found by its member name (`game:File.obj` is `File.obj` in the folder). Both of
build.py's naming (`src_Game_..._File.obj`) and an IDE's (`File.obj`) work. `--keep-going` skips a pass that refuses
the link and runs the rest, in Python, for measuring a link that doesn't match yet (`link7.py --compare`).

## Modding: the symbols file

The command-line builds' links write a symbols file next to their exe, from that link's own output
(`tools/linksymbols.py`, #4750): Matching's `build/gta_sa.symbols.txt` and `build/gta_sa_normal.symbols.txt` (the IDEs' Matching builds, which run no linksymbols.py, write none: their exes
are the same, so build.py's files are theirs too),
`link7.py --nonmatching`'s `build/link7/gta_sa_nonmatching.symbols.txt` from LINK 7.0's map, and `modern.py --link`'s
`build/modern/gta_sa.symbols.txt` from lld-link's. Each is `address name` lines (a readable name after a tab where the
name is decorated) under a first comment line naming the exe, its base, whether it can move and its sha256:

```
# gta_sa_nonmatching.exe i386 PE, base 0x400000, fixed, sha256 33b67e5b...
0053bc80 ?Initialise@CGame@@SA_NPBD@Z	public: static bool __cdecl CGame::Initialise(char const *)
```

A mod made with a non-matching build reads its own exe's file, as the addresses move whenever code does: the matching
exes' and `link7.py --nonmatching`'s are `fixed` (loaded at 0x400000), the clang exe's `relocatable` (/DYNAMICBASE: at
run time `GetModuleHandleA(NULL) + (address - 0x400000)`). [README.md](../README.md#modding-the-symbols-file) has the
format, what's left out and an example of a mod resolving a name from it. If a link can't write its file, the build
says why and fails. Normal runs no tool after its link, so it has no symbols file: its PDB has every name, for the
debugger and for tools that read PDBs (`dumpbin`, DIA, `llvm-pdbutil`), and the linker writes a map with `/MAP` if one
is wanted (Linker, Debugging, Generate Map File).

## A modern compiler (#3741)

A command-line build (the IDE projects don't run it: their Normal is Visual Studio's own compiler). For debugging and modding, the game and RenderWare also compile with a modern compiler. It never matches; `--link`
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
| `-DNONMATCHING` | every file's drafts, as the IDE projects' Normal does |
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
needs `tools/build.py` run once first (its `rc.exe` gives the resources, `build\rsrc-nonmatching\gta_sa.res` with NONMATCHING defined: the device selection
dialog with the renderer's list, #4686; the objects' order is `link/gta_sa.rsp`'s). `lld-link` is the devenv's,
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
- **Names.** Every name an object asks for is defined in `src/`, as for LINK's links: one nothing defines is an error
  (`/ALTERNATENAME`s from `config/aliases/` joined the last nine until they were defined; the folder went with #4873).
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
  tools\build.py`, or the IDE projects' Matching), whose map gives the objects' order and whose `build\rsrc\gta_sa.res`
  the resources. That build needs `capstone` (`py -3 -m pip install capstone`), which it checks for before it starts;
  no GNU ld since #4478.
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

Visual Studio's own debugger reads lld-link's PDB: open the exe as a project of its own (File, Open, Project/Solution,
`build\modern\gta_sa.exe`), set its working directory to `deps\game` and start it (#4713's win4 debugged it that way
through the IDE projects' former Modern configuration). The first lines `modern.py` prints say which renderers the exe
got and why one is missing.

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

- **Normal**: Visual Studio (the C++ workload with its MSVC build tools, and a Windows 10 or 11 SDK for vs2025) and
  **`deps\`** for the SDKs' headers and Win32's libraries (RenderWare's SDK headers, DirectX 9.0b, VS.NET 2002's
  Platform SDK headers, EAX, Ogg Vorbis, QuickTime 6, the Windows Media Format 9 SDK's headers). Nothing else: no
  Python, no LLVM, no game files.
- **Matching**: Visual Studio 2010 (vs2010) or 2017 or later (vs2025) with the C++ workload **with its MSVC build
  tools** (the workload's default): Matching compiles nothing with them, but a Makefile project still loads the toolset's props,
  and with the workload's required components alone (no MSVC) it stops at `MSB4019: ...
  Microsoft.VCToolsVersion.VC.14.52.props` not found (win4, #4838); no Windows SDK is needed for it. **`deps\`**, one of the three ways in the README's [Getting started](../README.md#getting-started): the
  prepared zip unzipped in the repository's root, `tools\fetch-deps.py` and `tools/extract-deps.sh`, or your own
  copies (a piece that's missing is a `GTASA0006` error naming it), and **Python 3** (3.8 or later) with `capstone`
  for the SecuROM pass (`py -3 -m pip install capstone`), the one Python step of vs2025's and vs2010's Matching.
  `ide\matching.targets` and `ide.cmd` run Python with `GTASA_PYTHON` if that's set (a
  full path to `python.exe`), else the `py` launcher, else `python` from the `PATH`; Microsoft Store's `python` stub
  doesn't count. No GNU ld, no MSYS2: LINK 7.0 is `deps\vc7\BIN`'s. No game files are needed to build.

Of `tools/`, Matching runs only the build's tools, the first group of [tools/README.md](../tools/README.md). Nothing
else: no compiler is installed, and the project files have no paths of anyone's machine in them.

## Keeping them current

The projects list every file of `src/` that git tracks, in filters by folder, to browse and search them, and Normal
compiles them. They're written by `tools/gen-ide.py`, so after adding, removing or renaming a file of `src/` run

```sh
python3 tools/gen-ide.py          # writes ide/
python3 tools/gen-ide.py --check  # exits 1 if ide/ isn't what it would write
```

and commit what changed: Normal doesn't compile a file its projects don't list, and the Matching builds (matching.targets,
VS.NET 2002's) don't compile a file their projects don't have, so LINK stops at its object. It writes `ide\jpeg-6b\` and `ide\libpng-1.0.12\` too, from
`thirdparty/` and `thirdparty/patches/`, so a change there is followed by `gen-ide.py` as well, and
`ide\matching.targets` and `ide\vs2002\`'s projects, so a change of `link/`'s response files, of build.py's precompiled-header lists or flags, or
of `config/libraries.csv` is too. The output only depends on the file list, `thirdparty/` and
those (the GUIDs come from fixed names), and it's CRLF, as Visual Studio writes it (`.gitattributes` keeps
it as it is), but for `ide\jpeg-6b\`'s and `ide\libpng-1.0.12\`'s files, which are the libraries' own bytes.
Don't edit the project files by hand: change `tools/gen-ide.py` instead. Settings you change in the IDE that it keeps
in the project file go when it's next written; the ones in `.user`/`.suo` files and `.vs\` stay.

## Tried, and not tried yet

On the user's Windows 11 laptop (2026-12-02, #4839), Visual Studio 2026 (18.12.1, MSVC 14.52, Windows SDK 10.0.26100)
built vs2025's Normal Win32 with `msbuild gtasa.sln /p:Configuration=Normal /p:Platform=Win32` (0 errors) and its exe
played (the scene hook's Grove Street at noon, on the HD 630); vs2025's Normal x64 (#4835, ide2) built and played
as Win32 does, on both GPUs, its saves and Win32's loading in each other ([x64](#x64-4835)); vs2010's projects built
in it with Visual Studio 2026's toolset given
(`/p:PlatformToolset=v145`) up to the link's `legacy_stdio_definitions.lib`, which VC10 doesn't need. VC10 (`deps\vc10`, under wine) compiled every file
of vs2010's Normal with its flags. `ide.py build Matching` ran `build.py --link7` on Linux. `tools\build.py --link7` itself (Matching's command) ran natively on Windows 11 (win3, 2026-12-02: python.org's
Python 3.10 with `capstone`, no MSYS2, no wine, about 90 s, from a folder with a space and brackets too), its exes
the Linux `--link7` build's bytes. The previous configurations' runs in Visual Studio 2026 (win4, #4838, 2026-12-02:
Visual Studio Community 2026 18.12 with the C++ workload and its MSVC build tools, no MSYS2, `GTASA_PYTHON` naming a
venv with `capstone` and `pefile`) are in the journal; what of them still applies:

- Matching's command, `build.py --link7` (then Compact and NormalMatching with `GTASA_LINK7=1`), built from vs2025's
  NMake project with `msbuild` and `devenv /build`, ending in `doesn't match` (#3750) with an error per function out of
  place; Clean removed what the configuration wrote.
- The error list: cl's `file(line): error C2065` (a deliberate error in a scratch copy) is an MSBuild error on the file
  and line, and so are `GTASA0001`, `GTASA0002` and the missing prerequisites' codes.
- F5 in the former Modern configuration started the clang exe in `deps\game` and stopped at a breakpoint in `osw.cpp`'s
  WinMain with lld-link's PDB's source, call stack and locals ([On Windows](#on-windows-with-llvms-installer-4713) has
  how to do that without the IDE projects). Without the game's folder as the working directory the exe doesn't start
  (`vorbisfile.dll` not found), which is why the projects set it.

Not tried: VS2005's projects (no Visual Studio 2005; Visual Studio 2026 doesn't load `.vcproj`), VS2010's IDE,
VS.NET 2002's solution ([above](#vsnet-2002-vs2002-3739)), and Matching under its own name from the IDE on Windows
(its command, `build.py --link7`, is what win4 ran there from the former configurations).
