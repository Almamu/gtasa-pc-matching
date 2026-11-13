# 2026-11-13: the logging compiler logs the frame layout (lgslot)

**Done:** `tools/patch-c2.py` gives cl 13's logging C2.DLL a fifth section, `.c2frm`, with hooks in the stack frame's
packing (`P2\stack.c`): `frame <fn> var` lines (each memory variable in the order it's packed, its size, alignment,
references, the slots it was refused and why, and the slot it got), a `slots` summary, `again` and `sort` lines, a
`slot` line per slot with its offset and a `place` line per variable in it, and the frame's `size`. Objects stay the
stock compiler's (12 units compared section by section and symbol by symbol with lgblk's coffcmp.py: VehicleModelInfo,
pathfind, World, PedGroup, Automobile, PointLights, Sprite, StencilShadows, Camera, EventHandler, Stats,
AEVehicleAudioEntity). Written up in docs/decompiling.md, "The frame".

**Learned:** the addresses: FRAME `1075a093` -> `1075b9f3` -> `1075c033`; `1075bdb7`/`1075cca1` build the list
(`10895210`, sorted by size, then references, a tie to whoever got its count first); `10776561` liveness, one set per
variable (`10895200`); `10777084` packs into 24-byte slots (`108951fc`: members, live-with, size, refs, parameter
offset, alignment), parameters' slots first, then `107785cc` (the last slot that's at least half the size and not
live); redo without parameter slots at 112 bytes, sort (`1079d2c0`, unstable quicksort by `1000*refs/size`) above 128;
offsets from the last slot down, so slot 0 is nearest esp; the size goes in the function symbol's +74h at `1075a1e2`.
Unoptimised functions go through `107b0812` instead (not logged). Frame sizes agreed with `sub esp` in 237 of 256
functions checked; a few get 4 bytes more from a later pass. On #2153's seven stack-slot drafts: 566140 MATCHES with
one combined `return pEntity` block (not landed here: World.cpp's chunk should take it, with --accept, after checking
`config/rewritten.csv`'s patched bytes at 566142); sub_5f8900's slots all come right with an `if (...) bForceFront =
true;` form (first difference +3f -> +113); 4c9680's with Android's if/else (its other problem, the else first, stays);
44e790's swap is DistNode2's operand order (the spilled pointers' numbers mod 4); 6a8c00 needs its unused GetSpeed
result not live with the damage calculators (form not found); 6ffbb0's original order can't come from a 12-byte Delta
(open); sub_70fae0's extra 12 bytes are its three `vecLight * fExtrude` temporaries live together.

**Next:** land 566140 (and try the bForceFront form on the rest of 5f8900). The liveness pass (`10776561`) could get
its own lines (which variables are live where), which 6a8c00 and sub_70fae0 need. Helpers in
`/home/owner/.cache/gtasa-pc/helpers/lgslot/` (README there): framesim.py replays a log's packing with changes,
framesearch.py searches them, tf.sh/annot.py diff a draft and name its stack operands.
