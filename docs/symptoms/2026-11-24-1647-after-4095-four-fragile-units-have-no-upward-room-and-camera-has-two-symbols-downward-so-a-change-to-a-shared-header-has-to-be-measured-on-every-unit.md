# After #4095 four fragile units have no upward room and Camera has two symbols downward, so a change to a shared header has to be measured on every unit

Family: tools

**Symptom:** you add something to a header many units read (an inline body, a declaration, an enumerator, an
include), or take something out of one. The build then stops matching in a unit you never opened, because a
count-fragile function there sits at the edge of its window.

**Try:** before landing, check the change against each fragile unit's room on the main you merge with. Both of these
measure all 64 shifts and keep the windows mod 64:

- `tools/count-windows.py --shifts -32:31`. `--reads Core/Pad.h` lists the fragile units whose includes reach a
  header, without compiling.
- crX's `cwprobe.py --repo WT --full` (`~/.cache/gtasa-pc/research/crX/bin/`).

Then price the change per unit with il-dump. A change of k symbols ahead of a unit's keys fits only if k is inside
its room. aud50 measured these rooms on #4095's tree (8398fd772; 1344 compiles), and they equal cmk's:

| unit (function) | room | edge |
|---|---|---|
| EventHandler 4c2610 | -31..+0 | no upward room |
| train 6f8170 | -31..+0 | no upward room |
| PedGroup 5f8180 | -5..+0 | no upward room |
| ControllerConfig 52fe10 | -12..+0 | no upward room |
| Stats 55a780 | -0..+1 | +1 only, in a scattered keep set; no downward room |
| carctrl 430050 | -0..+5 | no downward room |
| AEPoliceScanner 4e6f60 | -1..+5 (own stream -8..+5) | |
| Camera (518500 -5..+32, 51a740 -2..+10, 51b120 -12..+30, 51b850 -7..+29) | -2..+10 | removing 3 symbols ahead of its keys breaks 51a740 |
| StencilShadows 710d50 | -31..+3 | |
| TaskAttack 6240b0 | -31..+5 | |
| AEPedSpeech 4e4840 | -15..+32 | |
| gangwars 443de0 | -31..+20 | |
| shopping 49b6a0 | -10..+32 | |
| Init_overlay 5bd830 | -27..+21 | |
| SurfaceTable 55d0e0 | -31..+14 | |
| TaskPolice 68dc60 | -31..+21 | |
| RenderWare (VC6): d3d9convrt 8001e0, batextur 7f3ea0, bamatrix 7f16c0, baclump 749f70 | -31..+23, -22..+8, -31..+2, -22..+1 | only RW edits move them |

So one new symbol ahead of the keys breaks EventHandler, train, PedGroup or ControllerConfig, in any header they read.
Removing one breaks Stats or carctrl, and removing three breaks Camera. #4061's remaining tags are blocked by exactly
these edges: EventHandler at the top of its 0..27 window, and 51b850's persistantLampPostPosBirdy >= gHandShaker
([11-24-1647 (split)](2026-11-24-1647-a-home-for-a-global-the-unit-defines-between-two-of-its-keys-moves-only-the-keys-ahead-of-the-definition-and-cwpredict-misprices-it.md)).
A change that breaks one of these can still land if a set of measured moves sums round the window
([11-24-1647 (mod 64)](2026-11-24-1647-a-count-window-is-mod-64-so-when-a-units-keys-move-together-price-the-moves-as-one-subset-sum-of-measured-deltas-that-wraps-them-back-in-from-below.md)).
The rooms move with every header change on main, so re-measure on your own base. For a precompiled-header edit, also
run the three units with a PCH key with `--own` (Camera's 51b850, StencilShadows, AEPoliceScanner's 4e6f60). Raw
numbers: `~/.cache/gtasa-pc/fm/aud50/cwprobe-full.txt`.
