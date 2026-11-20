# A C common is placed by a row that reserves its room in the script

Family: tools

**Symptom:** a RenderWare file's uninitialised global (`RwFreeList RtAnimAnimationFreeListSpace;` in rtanim.c) is a
common: it has no section in the object, so data-rows.py had nothing to place and its bytes stayed in asm/bss. An
initialiser would make it a section, but in the file's own `.bss`, where the original doesn't have it: MS link laid
the original's commons out after every file's `.bss` (c9b0a8 on).

**Try:** give it a row of config/data/ like any section's (address, source, the common's name, its room). build.py
(since dat10) sees that the row's symbol is a common of its object and writes `__placed_d<address> = .; . =
__placed_d<address> + size;` there, with no input section. The common itself goes where config/aliases already sends
it (`"_RtAnimAnimationFreeListSpace" = "unk_c9b8e0";`), and the asm's label is a row of config/labels on the base, so a
script definition stands in for the common and ld gives it no room of its own. data-rows.py places commons this way:
it takes the common's name as the row's symbol, but only in the linker's commons area (c9b0a8 on): a common found
ahead of it is inside a file's own `.bss`, which means the original's was an initialised global (rpmatfx.c's
`MatFXInfo`, rpuvanim.c's `rpUVAnimModule`). The room between two commons (the 28 bytes after RtAnimAnimationFreeListSpace's 36, before the next
32-aligned one) can be the row's, as a section's zeros are.
