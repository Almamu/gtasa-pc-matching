# The PC SDK's rphanim isn't Android's

Family: game

**Symptom:** Android's `rphanim.cpp` gives the right code for most of the hierarchy functions, but some come out with code
the game doesn't have. The SDK's `rphanim.obj` and the game (#349) don't reset `nodeMatrix` and `nodeModelMatrix` to the
identity at the top of `RpHAnimHierarchyUpdateMatrices`'s two node loops, `HAnimRead` doesn't `memset` the matrix and node
arrays it allocates (only the hierarchy, `rep stosd` of 9 dwords), `RpHAnimHierarchyDestroy` clears
`pMatrixArrayUnaligned` before `pMatrixArray`, and the allocations' hints are `rwMEMHINTDUR_EVENT | rwID_HANIMPLUGIN`
(`0x3011e`) where Android passes 0. `RpHAnimIDGetIndex` compares `ID == nodeID` (`cmp [esi], edi`).

**Try:** start from Android's file and check each function against the SDK object with `fdiff.py`; the eight key frame
functions are a separate object, `plugin/hanim/stdkey.obj`, and the SDK also has `RpHAnimHierarchySetFreeListCreateParams`,
which the game's linker left out.
