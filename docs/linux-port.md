# The Linux port

A native **Linux x32** (i386) build of the PC game, with **CMake**, alongside the matching builds. It is a separate
effort from the IDE solutions (ROADMAP Phase 3) and changes nothing they build (user, 2026-11-30):

- **Compact and NormalMatching stay byte for byte.** Their gates are unchanged. The port's switch is `PLATFORM_LINUX`,
  defined only by `port/linux/CMakeLists.txt`. Its stand-in headers (`port/linux/include/`) are only on that build's
  search path, so cl 13 and VC6 see `src/` exactly as before.
- **Android's render and audio code** (`../gtasa-android/src`, the only source we may copy from) supplies the GL and
  OpenAL layers. It is ported **as close to the PC original as possible**: Android's visual and behavioural changes are
  left out (see [What not to take from Android](#what-not-to-take-from-android)).
- **x64 is for later** (#4421 covers the Windows side).

Tracking issue: #4427. This page is the plan; `port/linux/` is the skeleton.

## Where it stands (2026-11-30, skeleton)

`port/linux/CMakeLists.txt` compiles every unit of `src/` except the platform units, which are replaced as a whole and
listed in `port/linux/platform-units.cmake`. It builds them into three object libraries:

- `gtasa_game` and `gtasa_renderware`, from `src/`;
- `gtasa_platform`, the port's own code (`port/linux/platform/`).

Nothing is linked yet: there's no renderer, audio device or window. `port/linux/tools/compile-report.py` compiles every
unit with its own command, platform units included, and counts the results.

| compiler (`-m32`) | port units | platform units (to be replaced) | all of src/ |
|---|---|---|---|
| clang 21 | **415 of 416** | 0 of 54 | 415 of 470 |
| gcc 16 | **411 of 416** | 0 of 54 | 411 of 470 |

The ones still failing:

- `AEStreamThread.cpp` calls `SuspendThread`, which has no POSIX form: its `Pause` needs a cooperative one.
- With gcc only, four units through `TaskSeekEntity.h`, whose templates name `CPedGroups` and `CTaskSimpleStandStill`
  before any header declares them. cl 13 and clang's `-fdelayed-template-parsing` parse a template body at its
  instantiation; gcc's `-Wno-template-body` isn't enough, because an erroneous template can't be instantiated.

How a unit gets through, without touching `src/`:

- `gtasa_linux_compat.h` is forced in ahead of everything. It covers MSVC's keywords (`__int64`, `__declspec(align)`,
  `__forceinline`, calling conventions) and the CRT's other names (`stricmp`, `_snprintf`, `strupr`, `itoa`).
- Win32 and DirectX stand-in headers (`windows.h`, `mmsystem.h`, `objbase.h`, `guiddef.h`, `prerelease/dsound.h`,
  `prerelease/dinput.h` ...) give **types only**: what the shared headers keep as members (`DIJOYSTATE2`, `DSCAPS`,
  `WAVEFORMATEX`, `CRITICAL_SECTION`, `IStream`). They also declare one **Win32 subset**: the kernel calls generic
  units make (timers, the clock, plain files, threads, semaphores, critical sections, `lstr*`).
  `platform/win32.cpp` implements that subset on POSIX, with game paths resolved without case (`ResolvePath`).
- Any other Win32 or DirectX call stays undeclared on purpose. A unit that makes one is a platform unit.
- Flags: `-std=gnu++98` (cl 13's C++), `-funsigned-char` for the game (`/J`), the precompiled header's text forced in
  (`/FI`), `-iquote` of each source's folder (cl searches the folders of every open file), `-Wno-narrowing`, and with
  clang `-fdelayed-template-parsing`.

To try it:

```sh
cmake -S port/linux -B build/linux             # CC=clang CXX=clang++ for clang
cmake --build build/linux -- -k
python3 port/linux/tools/compile-report.py build/linux
python3 port/linux/tools/inventory.py          # the counts below
```

It needs a multilib compiler: Debian's `gcc-multilib`/`g++-multilib`, or `libc6-dev-i386`, or the distribution's i686
glibc. The RenderWare 3.6 SDK headers come from `deps/` (`GTASA_RW_INCLUDE`). The machine the skeleton was measured on
has no 32-bit glibc headers, so it was configured with an empty `gnu/stubs-32.h` on `CMAKE_C(XX)_FLAGS`, and with the
host's (arch-independent) Ogg Vorbis headers. Nothing was downloaded.

## Inventory

`port/linux/tools/inventory.py` counts Windows-only names in the code of `src/Game` and `src/RenderWare` (933 files,
comments ignored). 134 files have at least one; that excludes the 400 or so whose only hit is `#pragma once`, which
gcc and clang take.

| category | files | occurrences | where |
|---|---|---|---|
| `<windows.h>` and friends included | 27 | 30 | audio headers, controllerconfig.h, GenericGameStorage.h, 9 units for GUID placement |
| Win32 window and messages | 20 | 268 | win/osw.cpp (220), d3d9device.c (23), Frontend_PC.cpp |
| registry | 1 | 25 | win/osw.cpp |
| Win32 files and paths | 7 | 70 | AEDataStream, AEPCTrackLoader, AEUserRadioTrackManager, eecdstream_osw, osw.cpp |
| threads and sync | 10 | 40 | AEStreamThread, AESmoothFadeThread, eecdstream_osw, MemoryMgr |
| timers | 10 | 18 | Timer.cpp, AEAudioUtility, loadingscreen, savegame_overlay |
| DirectInput | 7 | 56 | win/osw.cpp (47), Pad.cpp, ControllerConfig.cpp |
| DirectSound and EAX | 12 | 104 | Audio/ (101) |
| movies (DirectShow, QuickTime, WMF) | 5 | 49 | osw.cpp (DirectShow movies), AudioFileQT and AEWMADecoder (user tracks) |
| Direct3D 9 and RenderWare's D3D9 API | 55 | 6,230 | RW driver/d3d9 (3,019), matfx D3D9 (1,458), RwStuff (806), Pipes/MBR (506), skin2 D3D9 (267) |
| `__asm` | 6 | 43 | RW cpuext.c, ssematml.c, skin2's ssematbl/x86matbl, d3d9device.c, osw.cpp |
| SEH (`__try`) | 0 | 0 | |
| MSVC-isms (`__declspec`, `__int64`, CRT `_` names, pragmas) | 40 | 129 | spread out; the compat header covers them |
| SecuROM/HASP | 1 | 1 | Main.cpp. HASP4's 77 functions are in asm/ and the SecuROM pass is post-link: neither is in the port |
| other Win32 (COM, GDI, system info) | 23 | 332 | osw.cpp, RW d3d9, Audio |

Also outside the compiled C:

- RenderWare's `driver/common/*.asm`: `baprocfp`, `x86matml` and `x86matvc`, which need C forms.
- `win/gta_sa.rc`, the resources.

### The platform units, by area

These are the 54 units in `platform-units.cmake`, about 66k lines.

| area | units | replaced by |
|---|---|---|
| window, messages, registry, video modes, DirectInput devices, DirectShow movies | win/osw.cpp | `platform/` on SDL2 (see the phases) |
| CD streaming (overlapped Win32 reads) | IOP/cdstream/eecdstream_osw.cpp | a pthread reader on the Win32 subset's files |
| audio device (DirectSound, EAX) | AEAudioHardwarePC, AEAudioChannel, AEStaticChannel_PC, AEStreamingChannel, AESmoothFadeThread | Android's OpenAL layer (`OALManagement`) with PC's rates and mixing |
| user tracks | AEWMADecoder, AudioFileQT, AEUserRadioTrackManager | portable decoders (Vorbis, and WAV; MP3 optional), XDG folder |
| input | Pad.cpp, ControllerConfig.cpp (DirectInput caps) | SDL2 into PC's own `CPad`/`CControllerConfigManager` |
| PC menu's cursor | Frontend_PC.cpp | SDL2 mouse |
| Direct3D 9 in the game | Pipes/MBR (4), RwStuff d3d9raster.c, d3d9texdic.c, TexturePool.cpp, RwCam.cpp, Renderer/StencilShadows.cpp, Core/Main.cpp | PC's pipelines rewritten on Android's GL emulation, PC logic kept |
| GUID placement only | Buildings/Building.cpp, Control/carctrl.cpp, conversations.cpp, gamelogic.cpp | a `PLATFORM_LINUX` guard on their DirectX includes (phase 1) |
| RenderWare's D3D9 driver | driver/d3d9 (14), plugin matfx/skin2/anisot D3D9 (8), src/badevice.c, world/pipe/p2/mbr/native.c | Android's RWMBR GL driver |
| x86 asm | driver/common/cpuext.c, ssematml.c | C forms |

## Android's counterparts

All paths below are in `../gtasa-android/src`.

### Renderer

War Drum's mobile RenderWare (RWMBR) lives in `RWMBR/SDK`:

- **`driver/mbr`**: the device and raster driver. Its main files are `baintogl` (1,004 lines), `barstate` (832),
  `baconvgl` (778), `basprigl` (530), `texcreate` (623), `bawines2` (video modes) and `bantexgl`.
  `texcreate.cpp`'s `_rwOpenGLNativeTextureReadD3D9` reads **PC D3D9 native textures**. That's the piece that lets
  PC's .txd/.img load without the mobile texture database. DXT needs `RQC_DXT`.
- **`rq/`**: the render queue, about 1.3k lines.
- **`rq/es2`**: the GLES2 backend, about 2.9k lines. `RQES2.h` is the only file that includes `<GLES2/gl2.h>`,
  `gl2ext.h` and `<EGL/egl.h>`. It holds the shader builder, textures, buffers and state.
- **`gl2toes2/`**: the fixed-function emulation (`emu_*`), about 4.7k lines. It covers lighting, matrices, the
  alternate render target, environment maps and skinning.

The game's pipelines in `Code/Pipes` (CustomBuilding, CustomBuildingDN, CustomCarEnvMap, plants, grass, CarFX)
instance through `emu_Arrays*` where PC uses D3D9 vertex buffers. `Code/RwStuff/TexturePool.cpp` is an empty stub, and
there's no counterpart of `d3d9raster.c` or `d3d9texdic.c`: `driver/mbr` and `src/texdb` replace them.

What it depends on:

- the `OS_*` layer (`OSWrapper/OS_BASE`, `OS_AND`) for the screen size, chip, swap, threads, mutexes and files;
- NvEvent's EGL (`OSWrapper/OS_AND/BUILD/jnilibs/nv_event`).

Android's own Linux port (`../gtasa-android/port/linux`) shows that the OS and EGL layer can be replaced by SDL2,
which gives a GLES 2.0 context with 24-bit depth and 8-bit stencil, with the rest unchanged.

### Audio

Android's audio is OpenAL. `Code/Audio/OALManagement.cpp/.h` has `OALBase`, `OALBuffer` and `OALSource`, with a trash
list under `OS_Mutex`.

- `AEAudioHardwarePC.cpp`, `AEAudioChannel`, `AEStaticChannel_PC` and `AEStreamingChannel` are PC's classes, ported to
  OpenAL sources.
- `AEDataStream` uses `OS_File*`, keeping the encryption flag.
- `AEStreamThread` and `AESmoothFadeThread` use `OS_Thread`.
- What it needs: OpenAL Soft (vendored there as 1.15.1, `OSWrapper/OAL/Soft`) and mpg123, which Android uses for its
  MP3 data.
- Android dropped EAX, Vorbis, user tracks (`AEUserRadioTrackManager` and `AEWMADecoder` are empty stubs, there's no
  `AudioFileQT`) and PC's raw banks: its `AEPCBankLoader`/`AEPCTrackLoader` are replaced by MP3 loaders.

## What not to take from Android

This is every place found where Android's render, audio or UI behaviour differs from PC's. The port keeps PC's: each
item says what's PC's truth. "Exclude" means don't port it; "PC values" means port the mechanism with PC's numbers;
"glue" means something the port has to provide instead. Line numbers are Android's
(`../gtasa-android/src/Code/...` unless they say otherwise).

**Shaders** (`RWMBR/SDK/rq/es2/RQES2ShaderBuilder.cpp`; PC's truth is D3D9's fixed function plus PC's pipelines)

1. **2D "gamma" boost**, `fcolor += fcolor*0.5` (:137). It's switched on around the HUD, fonts and messages (`Main.cpp`
   820/857/1009, `hud.cpp` 1464-1508). Exclude: `emu_GammaSet` does nothing.
2. **Lit vertex colour ×1.5 and `CAMERANORMALS` ambient ×1.5** (:361, :389). PC values (×1), checked against D3D9's
   lighting.
3. **Mobile specular**, `pow(...,10/9)*EnvMapCoefficient*2`, and skin specular ×0.125 (:401-417). Exclude, or match
   PC's car specular (`CustomCarEnvMapPipeline.cpp`).
4. **Backlight** (:195, :371, from `EmuLighting.cpp:278` when the effects setting is 3). Exclude.
5. **Fixed alpha-test discards** 0.2/0.5/0.8 (:141-168). Glue: use `rwRENDERSTATEALPHATESTFUNCTIONREF`, as PC does.
6. **Mip LOD bias** −0.5/−1.5 (:86-91). Exclude: PC's bias is 0.
7. **Fog clamped to 0.90** (:318), and distance fog off at Visuals 0 (`Core/Renderer.cpp:91`). PC's fog.
8. **Detail textures** from the texture database (`driver/mbr/barstate.cpp:169`) and the **water detail shader**
   (`SHADERFLAG_WATER`, `emu_SetWater`, `Vehicles/WaterLevel.cpp` 1042/1191). Exclude: PC's `CWaterLevel` rendering.
9. **Mali, Tegra and low-memory branches** (`RQES2Misc.cpp` 25-76). Glue: desktop caps forced.

**Post effects and colour**

10. **`CPostEffects::MobileRender`** (`Main.cpp:788`, `PostEffects.cpp:852`). It replaces PC's colour filter,
    radiosity, heat haze, grain, SpeedFX and darkness filter with grading from the mobile-only `colorcycle.dat`
    (`Init_overlay.cpp` 1676-1701, ×0.67). It also adds a pause desaturate and blur, and a brightness slider. Exclude;
    PC's `CPostEffects::Render` (`src/Game/Core/Main.cpp:674`, `PostEffects.cpp`'s `ColourFilter`, `Radiosity`,
    `HeatHazeFX`, `Grain`). Glue: the GL driver has to give PC's camera-texture raster (a copy of the back buffer),
    as D3D9's does.
11. **Brightness slider on the timecycle's ambient** (`TimeCycle.cpp:675`). Exclude: PC's gamma/brightness
    preference.
12. **Resolution scaling** of the render target, `640+(max−640)*res/100` (`Main.cpp` 879-896). Exclude: native size.

**Reflections and shadows**

13. **Car sphere-map reflections**. `CMirrors::MIRTYPE_SPHEREMAP` renders the scene into `reflBuffer`
    (`specialfx.cpp` 2457-2635) and `SetReflMap` uses it (`CustomBuildingDNPipeline.cpp:721`), behind
    `MS_CarReflections` (`CustomCarEnvMapPipeline.cpp` 288/367/411, `Main.cpp:689`). There's also a fake reflection
    on spec-only materials (:365). Exclude: PC's env-map texture only.
14. **The shadow render target** (`emu_BindShadowRenderTarget`, `Main.cpp` 698-707). Its distances are 256/512/32
    where PC's are 144/288/18 (`Shadows.cpp` 322-378, 601, 665, 801, 1837), and peds have their own realtime-shadow
    rules (`Ped.cpp` 3548-3589, `RealTimeShadow.cpp` 815-1106). PC's code (`Shadows.cpp`, `RealTimeShadow.cpp`).
15. **Sun reflection only at Visuals 3** (`Main.cpp:726`). PC's.

**Quality and LOD gates** (`MS_Visuals`, `MS_DrawDistance`, `MS_Traffic`): all excluded, PC's values kept

16. `FadeDistMult` 0/0.25/0.5/0.6 (`Core/Renderer.cpp` 196-232).
17. `SetLodDistanceScale(DrawDistance*0.875/100+0.875)` (`MobileMenuImpl.cpp:327`). PC's draw-distance preference.
18. `m_fFarClip` capped at 450/625/700/800 (`TimeCycle.cpp` 249-273).
19. Birds, skidmarks and glass gated (`Main.cpp` 745-755).
20. Particle rate ×0.5/0.75 (`fxEmitter.cpp:1065`).
21. Rain streaks halved (`weather.cpp` 597/847).
22. Moving fog at 25, or ×3/4 (`clouds.cpp:1259`).
23. `fluff.cpp:177`.
24. Traffic-light coronas (`trafficlights.cpp:254`).
25. Ped fade distance ×0.75 (`VisibilityPlugins.cpp:70`).
26. Peds 17/25 (`Population.cpp:786`). PC's is 25 (`src/Game/Peds/Population.cpp:115`).
27. Traffic density mode (`Game.cpp:694`, `EventHandler.cpp:4360`).
28. The second population update (`Game.cpp:668`).
29. Streaming limits for low specs, 15 MB and 16 vehicles (`FileLoader_overlay.cpp:2515`). PC's are 50 MB and 22, with
    gta.ini's override (`src/Game/Core/FileLoader_overlay.cpp:2764`, `Init_overlay.cpp:2146`).
30. Frame limiter at 30, or 20 (`win/GameState.cpp:192`). PC's `maxFPS` 30 (`src/Game/skeleton/skeleton.cpp:248`).
31. `MobileSettings` as a whole, with its per-chip defaults (`MobileSettings.cpp` 99-205). Exclude. Glue: where a
    ported file still asks it, answer with PC's preferences.

**HUD, UI and aspect**

32. **Aspect ratio** = screen width/height (`Renderer/Draw.cpp:31`), with no widescreen branch in the camera's FOV.
    PC's fixed 4:3, 5:4 or 16:9 from `m_PrefsUseWideScreen` (`src/Game/Renderer/Draw.cpp` 29-45, `Camera.cpp`
    2273/4532).
33. **The HUD's widgets.** The player info, wanted level, weapon icon and ammo, and health/armour/breath moved to
    `WidgetPlayerInfo.cpp`/`AdjustableHUD.cpp`. The radar's alpha and position come from
    `CTouchInterface::GetWidget(WIDGET_RADAR)` (`Radar.cpp`). Exclude every `Widget*`, `TouchInterface`,
    `AdjustableHUD`, `HoldEffect`, `TapEffect` and `Telemetry`. PC's `hud.cpp` and `Radar.cpp`.
34. **Button icons in text** via `CTouchInterface::DrawHelpIcon` (`font.cpp:744`). PC's `font.cpp`.
35. **The mobile menu** (`MobileMenu.cpp`, `MobileMenuImpl`, `MobileMenuMap`, `gMobileMenu.Update/Render`). Exclude:
    PC's `Frontend*.cpp` and `MenuSystem.cpp`.
36. **Cloud saves, billing, rate-the-app, `OS_ServiceOpenLink`**. Exclude.

**Input and camera**

37. **The `CHID*` classes, `TouchInterface`, and `Pad.cpp`'s `MobileSettings` branches** (steering type,
    accelerometer, analog tweak, auto-climb; `Pad.cpp` 638-2725).
38. **Camera sensitivities** from `MS_MouseSensitivity`/`JoypadLook`, the camera-height option, and lock-on and
    tap-to-target (`Camera.cpp` 1593-1730, 2916-2993, 3220, 3785). PC's `Pad.cpp`, `ControllerConfig.cpp` and
    `Camera.cpp`, with SDL2 feeding PC's mouse, keyboard and joypad state.
39. Android's Linux port keeps the HID layer and patches `hud.cpp`/`HIDKeyboard.cpp`: **not this port's approach**.

**Audio**

40. **22050 Hz context** (`AEAudioHardwarePC.cpp:116`). PC's 48000 Hz primary buffer and 44100 Hz channels
    (`src/Game/Audio/AEAudioHardwarePC.cpp` 780/810).
41. **Listener gain 0.5** and `AL_NONE` distance model. PC's level (1.0), checked for loudness against the Windows
    build.
42. **25 channels.** PC's: the hardware's channels − 7, or 48 software ones.
43. **MP3 banks and tracks** (`AEMP3BankLoader`, `AEMP3TrackLoader`, `AEMP3Decoder`). Exclude: PC's
    `AEPCBankLoader`, `AEPCTrackLoader` and `AEVorbisDecoder` on PC's data. Glue: PC's PCM in `OALBuffer`s, and
    streams on OpenAL's buffer queue.
44. **No EAX.** Glue: OpenAL Soft's EFX reverb set to what `InitialiseEAX` asks (`src/Game/Audio/AEAudioHardwarePC.cpp:65`),
    or a documented loss.
45. **HRTF and OpenSL pause.** Exclude.
46. **`MS_Autotune`, `MS_SFXVolume`, `MS_MusicVolume`.** PC's frontend preferences.
47. **User tracks** are Windows-only on PC (WMA, QuickTime). Glue: a portable decoder if they're wanted.

**What to take from Android:**

- `RWMBR/SDK/driver/mbr` (with the D3D9 texture reader), `rq`, `rq/es2` (with the shader edits above) and `gl2toes2`;
- `OALManagement`;
- the `OS_*` thread and mutex pattern.

## Dependencies

Nothing has been downloaded. Each of these needs the user's OK before it's fetched or vendored.

| dependency | for | Android uses it? | licence | i386 packages |
|---|---|---|---|---|
| gcc or clang with multilib (32-bit glibc headers and libs) | the build | the NDK's clang | GPL / Apache-2.0 | Debian/Ubuntu `gcc-multilib g++-multilib`; Fedora `glibc-devel.i686 libstdc++-devel.i686`; Arch `lib32-glibc lib32-gcc-libs` (multilib); Nix `pkgsi686Linux` |
| SDL2 (or sdl2-compat over SDL3) | window, GL context, keyboard, mouse, joypads | its Linux port, not libGTASA | zlib | `libsdl2-dev:i386`; Fedora `SDL2-devel.i686` (sdl2-compat since F42); Arch `lib32-sdl2-compat`; Nix `pkgsi686Linux.SDL2` |
| OpenGL ES 2.0 through EGL: Mesa, or NVIDIA's 32-bit driver, through libglvnd | the renderer (RWMBR's `rq/es2` as it is) | yes (GLES2 + EGL) | MIT (Mesa, libglvnd) | `libgles-dev:i386 libegl-dev:i386` plus the 32-bit drivers (`libgl1-mesa-dri:i386`); Fedora `mesa-libGLES-devel.i686 mesa-libEGL-devel.i686`; Arch `lib32-mesa lib32-libglvnd` |
| (later, optional) desktop OpenGL 2.1/3.x | where GLES on desktop is missing | no | — | `libgl-dev:i386` |
| OpenAL Soft | audio | yes (1.15.1, vendored) | LGPL-2.1+ | `libopenal-dev:i386`; Fedora `openal-soft-devel.i686`; Arch `lib32-openal`; Nix `pkgsi686Linux.openal` |
| libogg + libvorbis (vorbisfile) | PC's streams (AEVorbisDecoder, the stream thread) | no (Android uses MP3) | BSD-3-Clause | `libvorbis-dev:i386 libogg-dev:i386`; Fedora `libvorbis-devel.i686`; Arch `lib32-libvorbis`; Nix `pkgsi686Linux.libvorbis` |
| a movie decoder for MPEG-1 (`movies/Logo.mpg`, `GTAtitles.mpg`): pl_mpeg (one header), or FFmpeg's libavcodec/libavformat | osw.cpp's DirectShow movies | no (`AND_PlayMovie`; its Linux port stubs it) | pl_mpeg MIT, vendored; FFmpeg LGPL-2.1+ | pl_mpeg: none needed; FFmpeg `libavcodec-dev:i386` (Debian), `lib32-ffmpeg` (Arch) |
| (optional) mpg123 or dr_mp3 | MP3 user tracks, in place of QuickTime | yes (mpg123 1.13.3) | LGPL-2.1 / public domain | `libmpg123-dev:i386`, `lib32-mpg123` |
| zlib, libpng, libjpeg | already in the tree from their original releases (#2745) | yes | zlib / libpng / IJG | none (built from `thirdparty/`) |
| RenderWare 3.6 SDK headers (`deps/rw36`) | rwcore.h, rpworld.h ... | its own RWMBR headers | proprietary, the user's copy | none: `deps/` |
| CMake ≥ 3.16, Python 3 | the build and its reports | — | BSD-3 / PSF | everywhere |

32-bit packages are a risk in themselves. Ubuntu keeps its i386 libraries for Steam and Wine, Fedora still builds i686
user-space libraries, and Arch has them in `[multilib]`. They are all shrinking.

## Plan

Rough estimates, for one agent with reviews, assuming the renderer's interface question (risk 1) comes out well.

### Phase 0: skeleton (this pull request)

The compat layer, the stand-in headers, the Win32 subset, the CMake build, and the compile report and inventory.

### Phase 1: platform layer (2–3 weeks)

- Give the four GUID-placement units a `PLATFORM_LINUX` guard on their DirectX SDK includes. This is a `src/` change:
  it must leave both exes and the normal sha256 unchanged (it does if `__LINE__` reaches no code; check with
  build.py).
- Give `AEStreamThread::Pause` a cooperative form.
- Write `platform/` on SDL2: the entry point and event loop, video modes and the window (osw.cpp's `WinMain`,
  `WndProc` and display-mode code), and settings in an ini file where osw.cpp uses the registry.
- Port the CD stream to a pthread reader (eecdstream_osw.cpp).
- Make every `RwFopen`/`CFileMgr` path case-insensitive (`ResolvePath`).
- Link a first executable with the renderer and audio stubbed: the game runs headless to its first frame.
- With gcc, fix TaskSeekEntity.h's templates. Only in a way that's free for the matching build: those headers'
  symbol counts are count-fragile (EventHandler.cpp 4c2610), so if no free way exists, gcc stays unsupported and clang
  is the port's compiler.

### Phase 2: renderer (6–10 weeks, the main work)

- Bring `RWMBR/SDK/driver/mbr`, `rq`, `rq/es2` and `gl2toes2` in as `port/linux/renderer/` (or `src/RenderWare/driver/gl`
  under the switch), on PC's RenderWare 3.6 core (`src/RenderWare/src`, `world`, `plugin`) in place of
  `driver/d3d9`.
- Decide the public headers: the SDK's d3d9 `rwcore.h`/`rpworld.h`, or a port set with the GL platform's sections. The
  game's pipelines read D3D9's instancing structures from them.
- Rewrite matfx's and skin2's D3D9 pipelines on the GL ones (Android's `plugin/matfx/mbr`, `plugin/skin2/mbr`).
- Rewrite `src/Game/Pipes/MBR` (four units), `d3d9raster.c`, `d3d9texdic.c`, `TexturePool.cpp`, `RwCam.cpp`,
  `StencilShadows.cpp` and Main.cpp's D3D9 calls on `emu_*`, keeping PC's logic: CPU prelit lerp, PC's env map, PC's
  post effects with a back-buffer copy, stencil shadows.
- Apply the shader edits in [What not to take from Android](#what-not-to-take-from-android).
- Load textures through `_rwOpenGLNativeTextureReadD3D9` from PC's TXDs.
- Give RenderWare's asm (`cpuext.c`, `ssematml.c`, `driver/common/*.asm`) C forms.

### Phase 3: audio (2–3 weeks)

- Bring Android's `OALManagement` and its OpenAL forms of `AEAudioHardwarePC`, `AEAudioChannel`, `AEStaticChannel_PC`,
  `AEStreamingChannel` and `AESmoothFadeThread` in under the switch, with PC's numbers (audio items 40-46).
- Keep PC's bank and track loaders and the Vorbis decoder.
- EAX becomes EFX, or a documented loss.
- User tracks get a Vorbis/WAV (optional MP3) decoder and an XDG music folder.

### Phase 4: input (1 week, with phase 1)

- SDL2 keyboard and mouse into PC's `CPad` (osw.cpp's DirectInput mouse and keyboard reads).
- SDL joysticks into `DIJOYSTATE2`-shaped state for `CControllerConfigManager`, so PC's bindings and menu work as they
  are.

### Phase 5: movies (3–5 days)

Play `Logo.mpg` and `GTAtitles.mpg` through pl_mpeg (or FFmpeg) into a GL texture and an OpenAL source, ending on a key
press as DirectShow's window did.

### Phase 6: files, data and configuration (1 week)

- The game folder is the working directory, or `GTASA_DATA`.
- User files go in `$XDG_DATA_HOME/gtasa-pc`: saves (PC's "GTA San Andreas User Files"), `gta_sa.set`, screenshots and
  user tracks.
- The registry's settings go in an ini file there.
- Paths without case everywhere, including RenderWare's file system and the IMG archives' names.

### Phase 7: testing on Linux with the user's game files (ongoing, about 2 weeks to a first playable)

- A Linux version of `tools/playtest.py`'s frame checks.
- Screenshots of fixed scenes (title, a mission start, night driving, rain), compared with the Windows exe under wine,
  to keep the visuals PC's.
- A save made on Windows loads on Linux and back. Both are 32-bit, so the layouts match.

### Risks

1. **RWMBR is War Drum's RenderWare, not 3.6 PC's.** Its driver may assume RWMBR core changes (texdb hooks, `RQ`
   rasters). Check first: compile `driver/mbr` against PC's core headers and diff the device interface
   (`_rwDeviceGetHandle`, raster/texture plugin extensions, `RwStandardFunc` table).
2. **The game's pipelines are written against D3D9's instancing structures** (`RxD3D9ResEntryHeader`,
   `RxD3D9InstanceData`) in the d3d9 `rpworld.h`. The GL path has other ones, so rpworld.h's platform section has to
   be the port's.
3. **Visual faithfulness.** PC's look comes from D3D9's fixed function and PC's shaders. The ES2 shader builder has to
   reproduce it (lighting ×1, fog, alpha ref, no LOD bias), so it needs side-by-side comparisons (phase 7).
4. **Floating point.** cl 13 compiles x87. `-mfpmath=sse` can change physics, timing or replay behaviour at the
   margins; `-mfpmath=387 -ffloat-store` is the fallback to compare.
5. **Undefined behaviour cl tolerated:** aliasing (hence `-fno-strict-aliasing`), uninitialised locals, and MSVC's
   template parsing.
6. **32-bit graphics drivers and distribution support** are shrinking (see Dependencies).
7. **Keeping the matching builds untouched.** Every `src/` change for the port must keep both exes, the normal
   sha256, the count windows and `gen-ide.py --check` as they are. Prefer `port/linux/` over `src/`.
8. **gcc** needs the TaskSeekEntity.h fix or stays unsupported (phase 1).

## Milestone

The proposal: a GitHub milestone **"Linux port (separate)"**, with the tracking issue and one issue per phase, and a
one-line pointer in ROADMAP.md to this page. It isn't one of the IDE milestones 1-3.
