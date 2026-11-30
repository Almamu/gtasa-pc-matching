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
- So the CI job builds without the GL ES 2 renderer (the null one, as the headless Linux build) until #4662 settles how
  ANGLE is obtained. The options, for the maintainer: build ANGLE from its official source
  (chromium.googlesource.com/angle/angle, gn with `angle_enable_metal=true`, only libEGL and libGLESv2) in CI with
  the result cached by its commit, and the same on the user's Mac with a script in `port/macos/tools/`; or a
  third-party build (vcpkg's `angle` port, MacPorts), which would need the user's OK as a new source.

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
python3 tools/fetch-deps.py   # or from the public toolchain zip: deps/rw36/RW36/Graphics/rwsdk, deps/eax40/include, deps/dx90bsdk/sdk/Include
cmake -S port/linux -B build/macos -DCMAKE_BUILD_TYPE=RelWithDebInfo
cmake --build build/macos -j8
build/macos/gtasa-pc.app/Contents/MacOS/gtasa-pc --data "/path/to/GTA San Andreas"
```

CMake finds Homebrew's keg-only OpenAL Soft by itself (`/opt/homebrew/opt/openal-soft` or `/usr/local/opt/...`). The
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

- `build (arm64)` on `macos-15` (GitHub has retired `macos-14`: a job on it is refused as "not supported") and
  `build (x86_64)` on `macos-15-intel`: Homebrew's libraries, configure, build, the `.app`'s layout, load commands and
  signature. Then a **start with no game files**, first with Homebrew there (dyld's list of what it loads printed),
  then with Homebrew's Cellar moved away, so only bundled libraries can load. `start-check.sh` runs it in a scratch `HOME` four ways (no data folder,
  `--data` empty, `--data` missing, `$GTASA_DATA` empty): each must exit with status 1 and the data-folder message,
  and the user folder must have been made. Each start is limited to 60 s. The first run's start hung with no output until it was cancelled:
  sdl2-compat runs before `main` and, most likely, showed its can't-find-SDL3 alert. It looks for `libSDL3.dylib`,
  and with the bundle's link of that name the next run's starts ended at once.
- `universal`: the two joined, checked with `lipo` and `codesign`, started the same way, the x86_64 slice under
  Rosetta (the `macos-15` runner has it).
- The first green run: https://github.com/Almamu/gtasa-pc-matching/actions/runs/46532031362 (arm64 in 2 min,
  x86_64 in 5 min, universal 20 s). The `.app` has 6 libraries: SDL2 (sdl2-compat), SDL3, OpenAL Soft, libvorbis,
  libvorbisfile, libogg. FFmpeg comes in with the GL ES 2 renderer, as the movies draw with it.
- The `.app`s are kept as the run's artifacts for 7 days.

## Plan

Sub-issues of #4657:

- #4658: the dependencies and the renderer route. Done (above).
- #4659, #4660: the x86-64 and arm64 Linux builds, macOS's architectures. Done.
- #4661: the platform layer and the `.app` (this page). Built in CI; to be tried on a real Mac.
- #4662: the renderer, RWMBR on ANGLE: how ANGLE is obtained ([ANGLE](#angle)), the SDL window with an EGL context on
  Metal (`SDL_HINT_OPENGL_ES_DRIVER`, ANGLE's libEGL loaded by SDL), Retina scaling of the back buffer blit, full
  screen. Then the movies (they draw with the renderer).
- #4663: sound, movies and input on a Mac: OpenAL Soft on CoreAudio, the Game Controller framework through SDL, mouse
  capture and relative mode.
- #4664: the CI job. Done (above).
