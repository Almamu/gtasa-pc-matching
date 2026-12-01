# Renderers side by side (#4689, #4728) — WIP, paused 2026-12-01

The same scenes rendered by every renderer of every build, against the cl 13 exe's D3D9 (under wine, wined3d on
llvmpipe) as the reference. Paused at the user's change of priority (the Linux port first); what's here is what the
first runs gave.

## The harness

`port/linux/tools/side-by-side.py matrix REFERENCE --clang EXE --linux GTA_SA [--gpu] [--only LABELS] [--scene ...]`
runs each scene with each build and renderer, labelled `cl13-d3d9`, `clang-d3d9`, `clang-opengl`, `clang-vulkan`
(wine), `linux-gles2`, `linux-vulkan` (Xvfb, Mesa llvmpipe/lavapipe) and `linux-gles2-gpu`, `linux-vulkan-gpu` (SDL's
offscreen driver, `/dev/dri` alone in the sandbox, Vulkan on `$GTASA_GPU_VK_DRIVER_FILES`), keeps the frames already
taken, and writes `matrix.md`: each frame's |A-B| of 8x8 means and PSNR against `cl13-d3d9`, and each run's frame rate.
Changes for it:

- **Scene hook** (`scene-hook.patch`): an optional 21st value, the area (an interior's); the frame limiter off from
  "applied" on; "ready <frame> <fps>", the real frame rate (`GetTickCount`) over the last half of the frames; and
  `$GTASA_SCENE_MENU`, "ready" once the main menu has been up for `$GTASA_SCENE_FRAMES` frames.
- **Scenes**: `interior` (Burger Shot, area 10, from the maps' enex line FDBURG), `underwater` (off Santa Maria
  beach, camera at -6 m), `menu`.
- **Windows runs**: `renderer` (the clang exe's registry `Renderer`, its selection dialog taken with Return), output
  labels, `GTASA_PORT_LOG` and `GTASA_PORT_VULKAN_SHADER_LOG` beside the frame, wine's Vulkan pinned to lavapipe
  (`$GTASA_WINE_VK_DRIVER_FILES`, default NixOS's x86-64 lvp ICD). The clang exe has no cl 13 main loop for
  playtest.py's intro skip, so its logos are skipped by the Return pokes.

Builds: the cl 13 exe from `build.py --nonmatching --link7` and the clang exe from `modern.py --link`, both with the
hook (lld-link from the nix store via `GTASA_LLD_LINK`, the x86-64 `glslc` via `GTASA_GLSLC`); the port from
`nix-shell --pure nix/linux-port-shell.nix` **without** `--arg withXvfb true` (that shell puts the x86-64 libglvnd
first on `PKG_CONFIG_PATH`, and the link fails).

## First results (grove-noon, 800x600)

| run | \|A-B\| of 8x8 means | PSNR | fps |
|---|---|---|---|
| cl13-d3d9 (reference, wine) | — | — | 33.4 |
| clang-d3d9 (wine) | 0.5 | 32.9 | 34.9 |
| clang-opengl (wine, llvmpipe) | 11.6 (2.9 with PC's ramp on A) | 20.7 | 26.3 |
| clang-vulkan (wine, lavapipe) | 11.7 (2.9 with PC's ramp on A) | 20.5 | 20.7 |
| linux-gles2-gpu (RX 5700 XT, radeonsi) | 3.0 | 21.6 | 101.0 |
| linux-vulkan-gpu (RX 5700 XT, RADV) | 2.9 | 22.1 | 97.0 |

grove-evening: cl13-d3d9 27.5 fps, clang-opengl 21.2 fps, |A-B| of means 12.2 (the same ramp).

- **clang D3D9 = cl 13 D3D9** to within 0.5 levels.
- **The clang exe's OpenGL and Vulkan frames under wine are PC's gamma ramp brighter** than wined3d's D3D9: RWMBR
  applies the ramp at the swap, and the root window grab sees it, where wine's D3D9 sets it on the X screen that Xvfb
  ignores. With the ramp put on the reference (`compare --ramp-a 256`) they match it as the port does (2.9); OpenGL
  against Vulkan in the same exe: 0.3. On real Windows both would show the ramp: not a renderer difference.
- The rates were taken with four runs (two wine, two Linux) at once on a shared machine: relative only.

**#4728**: the -O SPIR-V table (glslc `-O`, measured with an env switch in a scratch tree, not committed) is 2,429 KiB
against 3,712 (713 modules, -35%), the exe 10.8 MB against 12.1; its frames weren't compared before the pause. The
shader logs gathered (25 flag sets, grove-noon on the three Vulkan runs) are all in the table already.

**Selection window, Linux**: the first start (nothing saved) showed it, Tab Tab Down chose Vulkan, the game ran on
Vulkan and settings.ini had `Renderer=vulkan`, `Display=0`; the second start's window wasn't seen by the script
within 60 s (not looked into: possibly the first run's process still ending).

## Left

The other eight scenes on every run, the Linux Xvfb (llvmpipe/lavapipe) runs, the Windows dialog flow
(the script exists: Tab Tab Down/Up across five starts), the -O frames, the shader sweep for #4728 (23 weathers at
three times across five places, 47 vehicles, 12 interiors, on RADV) and its `vkspirv.py --merge`; real Windows and
NVIDIA/Intel GPUs.
