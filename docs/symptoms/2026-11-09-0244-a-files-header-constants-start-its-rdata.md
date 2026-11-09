# A file's header constants are the first thing in its .rdata, which places a header-constant block when its .bss can't

Family: data

**Symptom:** a #383 header-constant block's `.bss` sits right at the edge of one file's data, with the next file's data
right after it (4 bytes from one file's last global, 0 from the next file's first), so the `.bss` alone can't say whose
it is.
`850d10`'s globals start at `c09290`, just before Ped.cpp's data at `c092a8`, and the block after it (`850dd0`) sits just
after Ped.cpp's data and right before PedAttractor.cpp's.

**Try:** look at the block's own `.rdata` constants too: `MAX_HORIZ_MOUSE_ACCEL`'s `0.005f`, and `HEADER_CONST_3_6`/`_50`
when it has the five. As the headers come first in each file, these are the first non-COMDAT `.rdata` the file has: in
all 29 of #1177's files the `0.005f` is the lowest of the file's own `.rdata` (handlingMgr.cpp, with the five first, has
its `3.6f`/`50.0f`/`1000.0f` just before it). So the data right after a block's three constants, up to the next block's,
is the block's file's. `850d10`'s `0.005f` at `86c26c` is followed at `86c278` by Ped.cpp's own constants, so it's Ped.cpp's;
`84fc20`'s at `866f3c` by Object.cpp's at `866f48`. Count only data the unit's object defines (through its
`config/aliases` rows), not `__real@`/`??_C@`/vtable COMDATs, which land in whichever file the linker took them from, and
treat labels only one unit's asm reads as weaker evidence. The other test that settled one-sided cases is one block per
file: Sprite.cpp's data ends at `c6a15c`, the `MIN`-only block `854a80` follows at `c6a160`, and the data after it is the
stencil-shadow functions' (filed under Sprite.cpp but a file of their own), whose own block is `854aa0`.
