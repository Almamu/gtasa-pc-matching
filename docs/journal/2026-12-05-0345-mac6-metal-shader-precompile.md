# 2026-12-05: the Mac's hitches, Metal's shader compiles (sa_modern#5171)

**Done.** The user saw the game lag from time to time on the Mac (Metal, M4 Pro, 120 Hz display). The cause is the
Metal backend's shader compiles: a shader the game meets for the first time is compiled on the render queue's thread
while the frame waits, 30-45 ms in Metal's compiler a stage (shaderc and SPIRV-Cross take 1-2 ms of it), 75 ms for the
two stages, and a frame that met several took 200-600 ms. The game has 2,846 different stages (tools/vkspirv.py's
`reachable()`, 2,288 flag sets: the pipelines, a texture, the alpha test, fog, the colour terms, 0-7 lights) and meets
new ones all through play. Metal keeps what it compiles in the app's cache folder (by the source, for every build of
the same bundle id), so only the first meeting of each costs, which is why it came "from time to time".

`RQMTLShader.mm` now compiles every one of them in the background as the renderer starts: at the first shader, the main
thread makes the builder's sources of `reachable()`'s sets (the same builder the draws use, so the same capabilities),
and a quarter of the cores (at most four threads, utility QoS) translate and compile them, the fewest lights and the
default pipelines first, into the backend's map of functions (now behind a mutex); a draw finds its shader made, and
one that isn't yet is compiled where it's met, as before. With an empty Metal cache it took 138 s on the M4 Pro
(while the game played); with the cache, 0.8 s. The functions cost about 50 MB (a footprint of 270 MB against 223 MB
at 75 s). `$GTASA_PORT_METAL_PRECOMPILE=0` turns it off.

**How it was found.** The user's game was sampled read-only (`sample`, 10 and 30 s), which showed where its time goes
but can't place a hitch. So headless runs of our own on the Mac: Metal on a `CAMetalLayer` in no window under SDL's
offscreen driver (mac4's uncommitted patch), and an uncommitted probe: a hook in `CGame::Process` that skips the intro
and moves the camera and the player at 40 m/s along nine points of Los Santos (Grove Street, downtown, Vinewood,
Santa Maria Beach, the airport and back; 131 s), and a per-frame log of the main thread's frame time with what the
Metal backend did in it (shader compiles, pipeline states, texture uploads, with their time) and what the main thread
waited on (`GTASA_PORT_RATE`'s render queue and CD stream counters). Frame limit 120.

Every frame of 25 ms or longer had a shader compile in it, but one of 21 that had only new pipeline states. Nothing
else made one: the CD stream wait was 0 (the
streaming reads run on their own thread), texture uploads took 45-55 ms in the whole run, and no long frame came from
SDL's events or the drawable's wait. Each build ran with a bundle id of its own (`GTASA_MACOS_BUNDLE_ID`) so that its
first run had an empty Metal cache; a run beside another process of the same bundle id gets a cache file of its own
(`functions1.data`), which is why the first probe runs were cold although the user's game had met the same shaders.

| run (131 s) | frames of 25 ms or more | of 50 ms or more | worst frame | compiles while drawing |
|---|---|---|---|---|
| before, first start | 21 (9.4 a minute) | 19 (8.5 a minute) | 610 ms | 39 shaders, 2,873 ms |
| before, second start | 2 (0.9 a minute) | 2 (0.9 a minute) | 252 ms | 53 shaders, 454 ms |
| after, first start | 9 (4.1 a minute) | 2 (0.9 a minute) | 100 ms | 0 |
| after, second start | 0 | 0 | 18.9 ms | 0 |

The second start before the fix still compiled 53 shaders: the peds and cars around differ from run to run, and with
them the flag sets. The long frames left on the first start after it are new pipeline states (8-10 ms each the first
time, 54 in the run, up to 9 in a frame); Metal caches those too, and the second start made 44 in 10 ms, so they are a
first-session cost only and need nothing of ours.

**Linux.** The same probe on the Linux port's x86-64 Vulkan build on this host's GPU (Radeon RX 5700 XT, RADV, SDL's
offscreen driver, in the bwrap sandbox): first start with empty caches 4 frames of 25 ms or more (1.8 a minute), worst
59 ms, 73 shaders compiled in 72 ms (shaderc, about 1 ms each) and 67 pipelines in 229 ms; second start one long frame
(121 ms: shaderc's first compile in the process, 53 ms a stage, for two sources new to its SPIR-V cache). So the cost is
Metal's: its compiler of the MSL takes 30-45 times what shaderc does, and the Vulkan backend keeps SPIR-V and its
pipeline cache on disk (`RQVKCache.cpp`). The i686 build found no 32-bit GPU driver here and ran on lavapipe, too slow
(30 fps) to tell anything.

**Not the cause.** Frame pacing (the limiter against the 120 Hz display and the layer's drawable wait), texture
uploads, streaming and SDL's events: none appears in a long frame of the probe runs. The main thread does wait often on
the render queue (`RQVertexBuffer::Set` flushing it), but that is throughput, spread over every frame.

**Next.** Ask the user whether the hitches are gone on their Mac (the first start of the new build still fills
Metal's cache for a couple of minutes in the background).
