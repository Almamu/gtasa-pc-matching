# 2026-11-24: FAKEMATCH tags accepted as readable, Game/Control (fma)

**Done.** The maintainer's 2026-11-24 ruling (step 1, see the RenderWare entry of the same morning) for
`src/Game/Control`, comments only.

Accepted (28 sites): carctrl.cpp's two clamp tests (sa_modern#3901), operator+'s operand order (sa_modern#3487) and the clears' order
(sa_modern#3014); conversations.cpp's else after the distance return (sa_modern#3818; its duplicate tag went in sa_modern#4032); entryexits.cpp's
GetEntryExit call (sa_modern#3464); garages.cpp's GetState and SetBodyDirtLevel calls (sa_modern#3473); pathfind.cpp's `for` (sa_modern#3818),
second Node (sa_modern#3489) and CandidateLink (sa_modern#3818); pedpath.cpp's `while` loops (sa_modern#2181); pickups.cpp's missing unused local
(sa_modern#3818) and bracket (sa_modern#3091); replay.cpp's declarations at the block's top and `Dir *= 0.25f` (gtasa-windows-matching#8); roadblocks.cpp's
four RandomRot brackets (sa_modern#2751); script.cpp's operand order (sa_modern#1118); script11.cpp's direct reads (sa_modern#3464) and pMemory
(sa_modern#3818); script12.cpp's and script13.cpp's declaration places (sa_modern#3818); script5.cpp's direct read (sa_modern#3473);
script8.cpp's repeated GetModelIndex (sa_modern#2814); script9.cpp's declaration place (sa_modern#2933) and if/else (sa_modern#3818).

Kept (unreadable): carctrl.cpp's pads (gtasa-windows-matching#1's eleven unused locals, sa_modern#3014's five) and UpdateCarOnRails' dead debug
block (sa_modern#2730); replay.cpp's dead CamPos read (gtasa-windows-matching#8) and PlayBackThisFrameInterpolation's parts (gtasa-windows-matching#9:
ScaleAllForced's pointer-arithmetic references, the self-comparison, the triple packet read, the 34-term probe);
roadblocks.cpp's dead flag block (sa_modern#2751) and always-true `bTrue` test (sa_modern#3175); script7.cpp's eight unused locals
(sa_modern#2351); script9.cpp's tube colour read from COLMISSIONTORUS (gtasa-windows-matching#17), which a reader can't follow without the comment.
