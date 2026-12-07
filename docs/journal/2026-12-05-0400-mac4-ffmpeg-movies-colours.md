# 2026-12-05: the ports' FFmpeg movies, red and blue swapped (sa_modern#5159)

**Done.** The user saw the intro movie with the wrong colours on the Metal build (Rockstar Games' logo blue, Rockstar
North's red), and then on the Linux port too. The cause is in the shared movie player, not in Metal.
`movie/dshow_ffmpeg.cpp` (sa_modern#4643) had FFmpeg write each frame into an 8888 raster as R, G, B, A (`AV_PIX_FMT_RGBA`).
Since sa_modern#4698 (sa_modern#4579), RWMBR's unlock reads a locked 8888 raster as D3D9's A8R8G8B8, which is B, G, R, A in memory
(`OpenGLRasterPixelsToRGBA`), so it swapped every movie frame's red and blue for GL ES, Vulkan and Metal alike.
FFmpeg now writes `AV_PIX_FMT_BGRA`.

The logo's colour (the mean of the coloured pixels) in back buffer shots taken through the intro, against
the movie's own frame (`ffmpeg`, Logo.mpg at 4 s and 12 s):

| | Rockstar Games (frame 750) | Rockstar North (frame 1050) |
|---|---|---|
| Logo.mpg | (215, 139, 2) | (15, 18, 102) |
| Linux x86-64, GL ES (llvmpipe), before | (2, 138, 214) | (102, 18, 14) |
| Linux x86-64, Vulkan (lavapipe), before | (2, 139, 214) | (102, 18, 14) |
| Mac, Metal (M4 Pro), before | (2, 139, 214) | (103, 19, 15) |
| Linux GL ES, after | (214, 138, 2) | (14, 18, 102) |
| Linux Vulkan, after | (214, 139, 2) | (14, 18, 102) |
| Mac Metal, after | (214, 139, 2) | (15, 19, 103) |

The Linux runs used `xvfb-check.py` on Xvfb with `GTASA_PORT_SCREENSHOT`. The Mac's ran with no window while the user
was using it: SDL's offscreen driver with `SDL_VIDEO_EXTERNAL_CONTEXT=1` (otherwise macOS's SDL2 makes every other
window a GL one) and a test-only, uncommitted patch to `window_sdl2.cpp` that gives the Metal backend a `CAMetalLayer`
in no window. Only the back buffer is read. Metal wasn't compensating for anything: its 8888 texture is
`MTLPixelFormatRGBA8Unorm` taking the unlock's R, G, B, A, as GL's `GL_RGBA` and Vulkan's `R8G8B8A8_UNORM` do.

**What else.** Nothing else had the swap. The movie player is the only port code that writes a raster; the game's own
CPU-written rasters (the radar, the loading screens) are written in D3D9's layout, as on PC. The 16-bit formats go
through the same unlock's conversion to R, G, B, A for every backend. A camera raster read back (screenshots,
`psGrabScreen`) is swapped to D3D9's B, G, R, X by the camera lock. The Windows x64 exe plays the movies through PC's
own DirectShow player (FFmpeg only for user tracks), so it was never affected.

**Learned.** The movie code (11-30) predates sa_modern#4698's D3D9 raster layout (12-01) and wasn't re-checked when that
landed. mac1's movie shots on 12-04 already showed Rockstar North red (105, 24, 20).
