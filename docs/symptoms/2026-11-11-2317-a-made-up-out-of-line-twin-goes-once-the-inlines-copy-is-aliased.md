# A made-up out-of-line twin of an inline can go once the inline's own copy is matched and aliased

Family: calls

**Symptom:** a caller calls an out-of-line function that has the same body as a header inline, and the source declares
a second, renamed function for it (`CWorld::GetSectorOutOfLine`, returning `CSector *`) because the inline's name was
taken by the inlined form elsewhere. Seen in `CRenderer::ConstructPtrList` (553540) and
`ScanSectorList_RequestModels` (555900), which call 407260 where `CGlass` inlines `CWorld::GetSector`.

**Try:** once the out-of-line copy is matched as the inline's own emitted copy (407260 is
`?GetSector@CWorld@@SAAAVCSector@@HH@Z`, from Collision.cpp, with its alias to `sub_407260`), write the caller as
Android does (`CSector *pSector = &CWorld::GetSector(BlockX, BlockY);`): cl keeps the call, and the alias links it.
Both renderer functions matched that way (FAKEMATCH #863). Dropping the twin's declaration from World.h flips
Stats.cpp's #1259 pad and PedGroup.cpp's #1602 pad (3 and 9 bytes).
