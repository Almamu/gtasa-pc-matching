# 2026-12-01: Linux port: a renderer start that explains itself, Vulkan's fallback to GL, `--diagnose` (lx37, #4745)

The user ran the Linux port on another computer (distro and GPU unknown): OpenGL showed a black screen at the start
and Vulkan crashed, where both work here in `nix/linux-port-shell.nix`. Most likely a missing 32-bit driver (the i386
build loads only 32-bit GL, EGL and Vulkan libraries); nothing in the output said which. The port now explains every
renderer start, falls back from Vulkan to GL, and has a report to paste from the other machine.

**Done** (port code only, nothing under `src/`; the matching builds are unchanged):

- **Vulkan never ends the game at its start** (`rq/vulkan/RQVKDevice.cpp`'s `Open`): the loader's version, the
  instance (`VK_ERROR_INCOMPATIBLE_DRIVER` said as "no Vulkan driver for this 32-bit build", a missing surface extension
  named), the surface, every device with why it isn't taken (Vulkan < 1.3, no `VK_KHR_swapchain`, no
  `VK_KHR_push_descriptor`, no dynamic rendering, no queue that presents), the device, the swapchain and the swap's
  pipeline are all checked; `Check` keeps the first failure while `Open` runs instead of `abort()`, and a failure tears
  down what was made and returns false with the reason (`PortRendererFailed`, `glue/rwmbr_os.cpp`). After the start a
  Vulkan error still aborts, now with its name and a hint. `GTASA_PORT_VULKAN_TEST_MASK` masks extensions or features
  for tests.
- **The fallback**: `PortRendererOpen` (Linux only) selects GL ES 2's backend when another one's context fails
  (`PortRenderFallBack`, `stubs/render_null.cpp`), makes the window again for GL (`PortWindowRecreate`) and goes on; a
  Vulkan window SDL can't make (no Vulkan driver for SDL's surface) falls back the same way in `main`. The saved
  renderer becomes OpenGL, and settings.ini's `RendererNote` ("Vulkan unavailable: \<reason\>") is shown under the
  selection window's lists at the next start (it grows by up to three lines); picking Vulkan again tries it again.
- **GL's start** (`platform/window_sdl2.cpp`): the context is made with the window (`StartGL`), through SDL's paths in
  turn: SDL's own; on X11 the other GL API (EGL or GLX: the hint is read when SDL makes its video device, so the video
  subsystem is started again, and set over the environment's); Wayland's or X11's driver when the other display is
  there; a config with no depth and stencil (the back buffer has its own when GL ES 3.0's blit is there). Each context
  is checked: `glGetString`, the blit, and a 4x4 RGBA4 framebuffer cleared to green must read back green. If every path
  fails, the game prints each one's error and shows a message box with them (`GTASA_PORT_NO_MESSAGE_BOX` for tests)
  instead of ending silently. llvmpipe/softpipe/swrast are said as software rendering (stderr, and the next selection
  window). The first three swaps' SDL errors are printed (a surface that never shows).
- **`diagnostics:` line** at every start (`platform/diagnostics.cpp`): the build's architecture, SDL's version and
  video driver, the renderer and what it runs on (GL's version/vendor/renderer; Vulkan's device, type, driver and
  loader), a fallback's reason, the Vulkan loader's version.
- **`gta_sa --diagnose`**: the environment, the GL/EGL/Vulkan libraries this build loads, libglvnd's EGL vendor files
  and the Vulkan ICD files (standard paths, `VK_DRIVER_FILES`/`VK_ICD_FILENAMES`/`VK_ADD_DRIVER_FILES`, NixOS's
  `/run/opengl-driver(-32)`) with whether each library loads here, Mesa's DRI drivers, the kernel's GPU driver and
  `/dev/dri`, EGL's default/X11/Wayland/surfaceless displays each with a GL ES 2.0 context, SDL's video drivers with
  X11's GLX and EGL paths and the Vulkan surface, and the Vulkan devices against the renderer's needs; a summary. All
  through `dlopen` (`${CMAKE_DL_LIBS}`), so it works in builds without GL ES or Vulkan. CI's `render-check.sh` runs it
  after each render check (status 0 and a summary required).
- **Docs**: docs/linux-port.md's new Troubleshooting section (the line, the report, what the game does, the 32-bit
  packages by distribution, NVIDIA's 32-bit libraries, the x86-64 build, the environment variables) and the README's
  Linux section.

**Verified** (i386 build, each run in `bwrap` with its own `/dev`, no `/run/udev`, a private `/tmp`, no network,
`ALSOFT_DRIVERS=null`; SDL's offscreen driver, or X11 on my own Xvfb :237 with only its socket bound in):

- GL and Vulkan start as before on llvmpipe/lavapipe, with the line.
- `VK_DRIVER_FILES=/nonexistent` (offscreen and X11): "SDL can't make a Vulkan window (no Vulkan driver for this 32-bit
  build?)", GL for the start, the game runs; the next start's selection window has OpenGL and the note (picture taken).
- `GTASA_PORT_VULKAN_TEST_MASK=` `VK_KHR_push_descriptor`, `dynamicRendering`, `vulkan1.3`, `present`, `devices`: each
  reason said ("no usable Vulkan device (llvmpipe ...: no VK_KHR_push_descriptor)" ...) and GL taken; frame 150 of the
  `dynamicRendering` run is the EAX logo, drawn by GL.
- `__EGL_VENDOR_LIBRARY_FILENAMES=/nonexistent`: offscreen (EGL only) tries both of its paths and ends with status 1,
  the message and the line; on X11 with `SDL_VIDEO_X11_FORCE_EGL=1` EGL fails and GLX is taken ("GL started on x11
  (GLX), after: x11 (EGL): Could not get EGL display").
- `--diagnose` with only the 64-bit ICDs given to the 32-bit build: each "wrong ELF class: ELFCLASS64",
  `vkCreateInstance` -9 (`VK_ERROR_INCOMPATIBLE_DRIVER`).
- x86-64 build: builds, a masked Vulkan falls back to GL, an unmasked one runs on lavapipe.
- `render-check.sh` (GL and Vulkan, now with `--diagnose`) and `start-check.sh` pass.
