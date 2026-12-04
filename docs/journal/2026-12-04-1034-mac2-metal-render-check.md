# 2026-12-04: the Metal render check in the macOS CI (#4664)

**Done.** `GTASA_PORT_RENDER_CHECK` on macOS checks the Metal renderer, as it checks GL ES and Vulkan on Linux:
`platform/render_check_metal.mm` (mac1's, held until #4983 landed) makes the window with its Metal layer, takes the
system's device, clears and presents one frame and reads back a cleared 4x4 texture. `window_sdl2.cpp`'s
`PortWindowRenderCheck` calls it in a Metal build (`GTASA_PORT_METAL`). The macOS workflow runs it after the `.app`'s
checks on both runners. Exit status 2 means the machine has no Metal device: the step passes with a notice and doesn't
fail.

On the user's Mac (M4 Pro, macOS 27.2.1, screen locked): `Metal device Apple M4 Pro (unified memory)`, `drawable
1280x960, command buffer completed, cleared texture reads 00ff00`, `ok`, exit 0.
