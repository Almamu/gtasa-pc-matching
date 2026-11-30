# 2026-12-01: the macOS port's renderer on MacPorts' ANGLE (mx5, #4662)

**Done:**

- **ANGLE from MacPorts** (user's decision, 2026-12-01). The CI job installs MacPorts 2.12.7 on each runner from its
  installer package, after three checks: the SHA-256 pinned in the workflow and listed in the release's checksums file,
  the GPG signature against Joshua Root's 2026 key (fingerprint pinned), and the Apple Developer ID signature. Then
  `port install angle` installs MacPorts' prebuilt archive (2.1.29252, commit a9d27357; nothing is built). `/opt/local`
  is cached as a tarball. docs/macos-port.md#ci lists every download with its URL.
- **MacPorts' angle has no Metal**: its Portfile builds with `angle_enable_metal=false` and `angle_enable_vulkan=false`.
  ANGLE runs on its desktop OpenGL backend (CGL), which every Mac still has. RWMBR's driver doesn't mind. A Metal ANGLE
  needs the port built from source with the switch on: that's #4680.
- **CMake** takes ANGLE from `GTASA_ANGLE_DIR` (`/opt/local`) by its files, not pkg-config, so no other MacPorts package
  can come before Homebrew's. `bundle-dylibs.py --extra` bundles libEGL; the executable links libGLESv2 itself.
- **SDL on ANGLE:** `window_sdl2.cpp` (Apple only) finds the libGLESv2 that dyld loaded and points SDL's
  `SDL_VIDEO_GL_DRIVER`/`SDL_VIDEO_EGL_DRIVER` at it and at the libEGL next to it. It also sets `SDL_VIDEO_FORCE_EGL`
  and `SDL_OPENGL_ES_DRIVER`. Without the paths, SDL would `dlopen` the bare names, and dyld doesn't look in the `.app`.
- **Retina:** the window is made with `SDL_WINDOW_ALLOW_HIGHDPI`, so the drawable is in pixels and lxp's blit scales
  the back buffer to them. The mode list adds the desktop's size in pixels. Full screen is the Linux port's
  (`SDL_WINDOW_FULLSCREEN_DESKTOP`).
- **FFmpeg is back:** the movies build with the GL ES 2 renderer, as on Linux. The `.app` now bundles 24 libraries.
- **`GTASA_PORT_RENDER_CHECK`**, in the shared window layer: it makes the window and the GL ES 2.0 context, prints GL's
  strings, shows one cleared frame and exits, before the data folder is looked for. `port/macos/tools/render-check.sh`
  runs it in CI. On Linux under Xvfb it passes on Mesa llvmpipe (OpenGL ES 3.2).
- **The CI result:** the render check passes on both runners with Homebrew and MacPorts moved away, on the bundled
  ANGLE. It reports `ANGLE (Apple Inc., Apple Software Renderer, OpenGL 4.1 APPLE-21.1.1)`, `OpenGL ES 3.0`, no GL
  error. The runners have no GPU, and Apple's software OpenGL renderer stands in.
- **Universal:** the first run's join failed. Homebrew's arm64 and Intel FFmpeg bottles load different library
  versions (libcrypto/libssl 4 against 3, x265 217 against 216). `make-universal.py` now keeps a library only one side
  has as a single-architecture file, since each slice keeps its own load commands.

**Linux:** i386, x86-64 and aarch64 build. src/ is untouched, and the matching gates pass.

**Left:** #4680 (Metal ANGLE), and trying the `.app` on a real Mac (Retina, full-screen Spaces, movies), which is
#4663's.
