# The macOS port

The PC game on macOS (Apple Silicon and Intel), as a `.app`, next to the Linux port ([linux-port.md](linux-port.md),
#4427) and the x64 build (#4421). Tracking issue: #4657. The same rules as the Linux port's apply (user, 2026-11-30):

- **Compact and Normal stay byte for byte.** The port's code is behind its platform define, and `src/` changes only
  through `GTA_PORT` forms (an `#if defined(GTA_PORT)` arm with the original text in the `#else`).
- **PC's own code over thin platform layers**, PC's visuals and behaviour only (no Android visual changes).
- **No game files** in the tree, in CI or in the `.app`: the player points it at their own copy of the PC game.

## Decisions (#4658, user, 2026-11-30)

- **Renderer: ANGLE.** RWMBR's GL ES 2 driver (the Linux port's, from Android) runs unchanged on ANGLE's GL ES on
  Metal. The alternative, a desktop GL 4.1 core backend for RWMBR, was not taken: GL is deprecated on macOS and it
  would mean translating the ES shaders.
- **Libraries from Homebrew, bundled into the `.app`:** SDL2 (Homebrew's `sdl2`, which is now sdl2-compat on SDL3),
  OpenAL Soft (EFX), FFmpeg, libvorbis/libogg, and ANGLE's libEGL/libGLESv2. They're copied into
  `Contents/Frameworks` at build time, so players install nothing.

### ANGLE

Checked 2026-11-30 (#4661):

- **Homebrew has no ANGLE**: no formula (`angle`, `libangle`) or cask provides libEGL/libGLESv2 for macOS.
- **Google publishes no ANGLE binaries.** Chrome for Testing and Electron, the official builds that carry ANGLE, now
  link it into their framework: Chrome for Testing 158's `chrome-mac-arm64.zip` and Electron 45.5's
  `electron-v45.5.0-darwin-arm64.zip` hold no `libEGL.dylib`/`libGLESv2.dylib`, and the headless shell's two are
  736-byte stubs. There is no official prebuilt to fetch.
- **User's decision (2026-12-01, #4662): MacPorts' `angle` port.** The other libraries stay Homebrew's; ANGLE's
  `libEGL.dylib` and `libGLESv2.dylib` are bundled into the `.app` like them.

What MacPorts' port is (checked 2026-12-01, `graphics/angle/Portfile`, version 2.1.29252, ANGLE commit a9d27357):
built with gn, `is_official_build=true`, and **`angle_enable_metal=false`, `angle_enable_vulkan=false`**: its only
backend on macOS is ANGLE's **OpenGL one** (desktop GL 4.1 through CGL), not Metal. Apple's OpenGL is deprecated but
still there on every Mac, on Apple Silicon implemented on Metal by Apple. RWMBR's GL ES 2 driver doesn't care which
backend ANGLE uses. A Metal ANGLE from MacPorts would mean building the port from source with that switch on (a local
copy of its Portfile): #4680, with a Mac to compare the two on. MacPorts has prebuilt archives of it
for macOS 15 (`angle-*.darwin_24.arm64.tbz2`, `.x86_64.tbz2` on packages.macports.org), so `port install angle` takes
a minute; it has no universal variant worth using (gn builds one architecture), and needs none: each architecture's
build takes its own, and `make-universal.py` joins them. The installed files: `/opt/local/lib/libEGL.dylib`,
`libGLESv2.dylib` (install names absolute, `/opt/local/lib/...`), `include/EGL`, `GLES2`, `KHR`, and pkg-config files.

### Renderer

The Linux port's renderer as it is (docs/linux-port.md#renderer: RWMBR's GL ES 2 driver from Android, lxp's GPU blit of
the back buffer), on ANGLE:

- **CMake** takes ANGLE from `GTASA_ANGLE_DIR` (`/opt/local`) by its files (`lib/libGLESv2.dylib`, `lib/libEGL.dylib`,
  `include/GLES2/gl2.h`), not through pkg-config: MacPorts' pkg-config folder ahead of Homebrew's could pick up
  another package of MacPorts'. The executable links `libGLESv2`; `libEGL` is bundled with `bundle-dylibs.py --extra`.
- **SDL** (Homebrew's sdl2-compat on SDL3, whose Cocoa video has EGL support for ANGLE) makes the window's context
  through EGL: `window_sdl2.cpp` finds the `libGLESv2.dylib` dyld loaded for the executable (the `.app`'s
  `Contents/Frameworks`, or `/opt/local/lib` unbundled) and sets SDL's `SDL_VIDEO_GL_DRIVER` and
  `SDL_VIDEO_EGL_DRIVER` to it and the `libEGL.dylib` next to it (SDL would otherwise `dlopen` the bare names, which
  dyld doesn't look for in the `.app`), with `SDL_VIDEO_FORCE_EGL` and `SDL_OPENGL_ES_DRIVER`. ANGLE's libEGL loads its
  libGLESv2 from its own folder. The same settings in the environment win.
- **Retina:** the window is made with `SDL_WINDOW_ALLOW_HIGHDPI` (SDL3's high pixel density; `Info.plist` has
  `NSHighResolutionCapable`), so its drawable is in pixels and the renderer's blit scales the game's back buffer to
  the display's own pixels. The mode list adds the desktop's size in pixels (SDL's modes are in points) and the
  standard sizes up to it.
- **Full screen** is the Linux port's: `SDL_WINDOW_FULLSCREEN_DESKTOP` (on macOS a full-screen Space), no mode
  change, `$GTASA_PORT_WINDOWED` for a window.
- **Movies:** FFmpeg (Homebrew's) is back with the GL ES 2 renderer: `movie/dshow_ffmpeg.cpp`, as on Linux.
- **`GTASA_PORT_RENDER_CHECK`** (any value): the window and its GL ES 2.0 context as the renderer makes them, GL's
  vendor, renderer and version printed, one cleared frame shown, and out (0 if it worked), before the data folder is
  looked for: no game files needed. It's the shared window layer's, so it works on Linux too (on Xvfb: Mesa
  llvmpipe, OpenGL ES 3.2); the headless layer fails it. `port/macos/tools/render-check.sh APP` runs it in a scratch
  `HOME`, limited to 60 s.

## Layout

The Linux port's folder is the shared POSIX layer: **`port/linux/` builds both**, with the Apple-only parts under
`__APPLE__` in the same files, and `port/macos/` has what only the `.app` needs.

- `PLATFORM_LINUX` keeps its name and is defined on macOS too. It names the shared POSIX port layer: `src/`'s eight
  tests of it all mean "a port: no DirectX SDK, the port's device", which holds on macOS. Renaming it to a
  `PLATFORM_POSIX` would touch `src/` for nothing.
- `PLATFORM_MACOS` is defined on macOS as well, for anything Apple-only that a define should name. The platform
  layer's own Apple arms test `__APPLE__`, as system code does.
- `port/macos/`: `bundle.cmake` (the `.app`, included by `port/linux/CMakeLists.txt` on Apple), `Info.plist.in`, and
  `tools/`: `make-icon.py` (the icon, drawn at build time: no image in the tree, none of the game's),
  `bundle-dylibs.py` (the libraries into the `.app`), `make-universal.py` (two `.app`s into one) and
  `start-check.sh` (CI's start with no game files).

### Platform layer

What the shared layer needed for macOS (#4661):

| Linux | macOS |
|---|---|
| unnamed POSIX semaphores (`sem_init`, `sem_timedwait`): Win32 semaphores in `win32.cpp`, RWMBR's `OS_Semaphore` | `sem_init` fails with `ENOSYS` and there's no `sem_timedwait`: `platform/port_semaphore.h`'s `PortSemaphore`, a count under a mutex and condition on Apple, `sem_t` on Linux as before |
| `fopencookie` for text-mode reads (CR LF to LF) | BSD's `funopen`, with the same reader |
| `pthread_setname_np(thread, name)` | names only the calling thread: the render queue's thread names itself |
| `__executable_start` in the stack-check message | not in Mach-O: libSystem's own `__stack_chk_fail` stays |
| `/proc/self/fd/<n>` for a folder path too long for the game's buffers | no `/proc`: a symlink `/tmp/gtasa-<uid>-<hash>` to the folder, made by and for the user |
| `$XDG_DATA_HOME/gtasa-pc`, `~/.local/share/gtasa-pc` | `~/Library/Application Support/gtasa-pc` |

Everything else in `port/linux/platform/` (the Win32 subset, the CD stream on pthreads, settings, DirectInput on SDL,
the crash handler with `backtrace`), `audio/` and `movie/` is POSIX and SDL and builds as it is. The 64-bit forms are
the x86-64 and arm64 Linux builds' (#4659, #4660): macOS is LP64 like Linux, and its arm64 build gets
`-ffp-contract=off` as Linux's does.

### Folders

- **Data folder:** `--data <folder>`, else `$GTASA_DATA`, else the working directory, else the one remembered from the
  last start that found it (`data-folder` in the user folder), else the folder the `.app` is in. A `.app` started from
  the Finder starts in `/`, so a first start from Terminal with `--data` (or the `.app` put in the game's folder) is
  what sets it; a folder chooser at first start is for #4662/#4663, with a Mac to try it on. The remembered folder is
  shared with Linux.
- **User folder** (saves, `gta_sa.set`, Gallery, User Tracks, `settings.ini`): `$GTASA_USER_DIR`, else
  `~/Library/Application Support/gtasa-pc`.
- An older macOS gives a Finder start a `-psn_...` argument: it's dropped.

## Building

On a Mac with Xcode's command line tools and Homebrew:

```sh
brew install cmake pkgconf sdl2 openal-soft ffmpeg libvorbis libogg
sudo port install angle       # MacPorts (https://www.macports.org/install.php): ANGLE, in /opt/local
python3 tools/fetch-deps.py   # or from the public toolchain zip: deps/rw36/RW36/Graphics/rwsdk, deps/eax40/include, deps/dx90bsdk/sdk/Include
cmake -S port/linux -B build/macos -DCMAKE_BUILD_TYPE=RelWithDebInfo
cmake --build build/macos -j8
build/macos/gtasa-pc.app/Contents/MacOS/gtasa-pc --data "/path/to/GTA San Andreas"
```

CMake finds Homebrew's keg-only OpenAL Soft by itself (`/opt/homebrew/opt/openal-soft` or `/usr/local/opt/...`), and
ANGLE in `/opt/local` (`-DGTASA_ANGLE_DIR=` for another prefix; without it the renderer is the null one, and
`-DGTASA_PORT_RENDERER=gles2` stops with a message). The
same switches as on Linux apply: `-DGTASA_PORT_WINDOW=headless`, `-DGTASA_PORT_AUDIO=null`, and so on.

### The .app

`gtasa-pc.app/Contents/MacOS/gtasa-pc`, with `Info.plist` (bundle id `io.github.almamu.gtasa-pc`, high resolution,
category games, `LSMinimumSystemVersion` the deployment target or the build machine's macOS, as Homebrew's bottles are
built for it) and `Resources/gtasa-pc.icns`. After each link `bundle-dylibs.py` copies every library the executable
loads from outside `/usr/lib` and `/System` into `Contents/Frameworks`, recursively, points the load commands at
`@rpath/<name>` (rpath `@executable_path/../Frameworks`), adds sdl2-compat's SDL3 (loaded with `dlopen`, so no load
command names it), and signs each library and the `.app` ad hoc. `-DGTASA_MACOS_BUNDLE_LIBS=OFF` only signs.

### Universal

Homebrew's bottles are the build machine's architecture only, so one build is one architecture
(`CMAKE_OSX_ARCHITECTURES` arm64 or x86_64, the build machine's by default; arm64 is `GTASA_PORT_ARCH` aarch64). The
universal `.app` is two builds joined: `make-universal.py arm64/gtasa-pc.app x86_64/gtasa-pc.app gtasa-pc.app` runs
`lipo` on each Mach-O file and signs the result again.

## CI

`.github/workflows/macos-port.yml` (#4664): on pull requests that touch `port/**` or the workflow, and by hand
(`workflow_dispatch`). It's separate from `verify.yml`, whose `gates` stays the one required check. No secrets and no
game files: the SDK headers (RenderWare, EAX 4.0, DirectX) come from the public toolchain zip, checked against
`config/deps-zip.sha256`.

- **What's downloaded** (#4662), besides Homebrew's bottles and the toolchain zip:
  - MacPorts' installer for the runner's macOS, `MacPorts-2.12.7-15-Sequoia.pkg` (or `-26-Tahoe.pkg`), from
    `github.com/macports/macports-base/releases/download/v2.12.7/`, with its detached signature (`.pkg.asc`) and the
    release's checksums file `MacPorts-2.12.7.chk.txt`; and the signing key, Joshua Root's 2026 key, from
    `trac.macports.org/raw-attachment/wiki/jmr/jmr_at_macports_org-2026.pubkey` (the one www.macports.org/install.php
    links). The installer is checked three ways before it's installed: its SHA-256 against the one pinned in the
    workflow (`MACPORTS_PKG_SHA256_<major>`, taken from the checksums file, which must list the same), its GPG
    signature (`VALIDSIG` with the pinned fingerprint `38C7BEED648DCC82A2FA341A87A7C502C1815ACB`; gnupg from Homebrew
    if the image has none), and its Apple Developer ID Installer signature (`pkgutil --check-signature`: Joshua Root,
    QTA3A3B7F3).
  - `port selfupdate`: MacPorts' ports tree and base check from `rsync.macports.org`.
  - `port install angle`: MacPorts' prebuilt archive `angle-2.1.29252_0.darwin_24.<arch>.tbz2` from
    packages.macports.org, which `port` checks against MacPorts' own archive signing key. Nothing is built from
    source; angle has no runtime dependencies.
  - `/opt/local` is then kept as a tarball in the Actions cache, by MacPorts' version, the macOS version, the
    architecture and `ANGLE_CACHE_REV` (bumped by hand for a newer angle), so later runs download none of it.
- `build (arm64)` on `macos-15` (GitHub has retired `macos-14`: a job on it is refused as "not supported") and
  `build (x86_64)` on `macos-15-intel`: Homebrew's libraries, configure, build, the `.app`'s layout, load commands and
  signature. Then a **start with no game files**, first with Homebrew there (dyld's list of what it loads printed),
  then with Homebrew's Cellar moved away, so only bundled libraries can load. `start-check.sh` runs it in a scratch `HOME` four ways (no data folder,
  `--data` empty, `--data` missing, `$GTASA_DATA` empty): each must exit with status 1 and the data-folder message,
  and the user folder must have been made. Each start is limited to 60 s. The first run's start hung with no output until it was cancelled:
  sdl2-compat runs before `main` and, most likely, showed its can't-find-SDL3 alert. It looks for `libSDL3.dylib`,
  and with the bundle's link of that name the next run's starts ended at once.
- **The renderer's start** (#4662): `render-check.sh` with Homebrew's Cellar and MacPorts' `/opt/local` moved away.
  The runners are virtual machines with no GPU, and ANGLE (OpenGL backend) gets **Apple's software renderer** there:
  `ANGLE (Apple Inc., Apple Software Renderer, OpenGL 4.1 APPLE-21.1.1)`, `OpenGL ES 3.0 (ANGLE 2.1.29252 git hash:
  a9d273575638)`, on both arm64 and x86_64, a 640x480 drawable (no Retina display there), no GL error. So the check
  is a real one: SDL's Cocoa EGL path, the bundled libEGL and libGLESv2, a context and a swap.
- `universal`: the two joined, checked with `lipo` and `codesign`, started the same way (and the render check), the
  x86_64 slice under Rosetta (the `macos-15` runner has it). Homebrew's arm64 and Intel bottles needn't be at the same
  versions: in #4662's run FFmpeg's OpenSSL was `libcrypto.4`/`libssl.4` on arm64 and `.3` on Intel, and x265 217 and
  216. `make-universal.py` keeps a library only one side has as it is, one architecture: each slice of the joined
  files loads only its own names.
- The first green run: https://github.com/Almamu/gtasa-pc-matching/actions/runs/46532031362 (arm64 in 2 min,
  x86_64 in 5 min, universal 20 s). The `.app` has 6 libraries: SDL2 (sdl2-compat), SDL3, OpenAL Soft, libvorbis,
  libvorbisfile, libogg. With the renderer (#4662) it has 24: those, ANGLE's libEGL and libGLESv2, and FFmpeg's
  libavcodec, libavformat, libavutil, libswresample, libswscale with what Homebrew's FFmpeg loads (libSvtAv1Enc,
  libdav1d, libvpx, libx264, libx265, libmp3lame, libmpg123, libopus, liblzma, OpenSSL's libssl and libcrypto).
- #4662's runs: see its PR.
- The `.app`s are kept as the run's artifacts for 7 days.

## Plan

Sub-issues of #4657:

- #4658: the dependencies and the renderer route. Done (above).
- #4659, #4660: the x86-64 and arm64 Linux builds, macOS's architectures. Done.
- #4661: the platform layer and the `.app` (this page). Built in CI; to be tried on a real Mac.
- #4662: the renderer, RWMBR on ANGLE ([Renderer](#renderer)): MacPorts' ANGLE installed in CI and bundled, the SDL
  window's EGL context on it, Retina, full screen, FFmpeg's movies, the render check. Built and started in CI; to be
  tried on a real Mac. MacPorts' ANGLE has its OpenGL backend only (`angle_enable_metal=false`): Metal is #4680.
- #4663: sound, movies and input on a Mac: OpenAL Soft on CoreAudio, the Game Controller framework through SDL, mouse
  capture and relative mode.
- #4664: the CI job. Done (above).
