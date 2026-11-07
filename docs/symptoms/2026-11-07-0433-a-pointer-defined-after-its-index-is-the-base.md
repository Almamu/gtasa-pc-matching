# A pointer local defined after its index can become the base

Family: locals

**Symptom:** `[index + pointer + n]` where the original has `[pointer + index + n]`, in bytes that
[the protection didn't touch](2026-11-07-0433-the-protected-code-was-rewritten-and-it-shows.md).

**Try:** the order the two are defined in, not their declarations alone. `_rwFreeListFreeReal` (801d50) matched with `heap = link +
8` moved below `heapElement = entryIndex >> 3`, after a subscript in either order, `*(heap + n)`, a signed index and inlining
`heap` all left it. A small test agrees: `p = gp; i = gi; use(0); p[i]` reads `[i + p]` and the two assignments the other way round
read `[p + i]`, whichever is declared first. It's no general fix. `LockPipelineExpandData` (all 6 orders of its declarations),
`RwResourcesSetArenaSize`, `SetBreakInfo` (59d7f0) and `IsPathToDoorBlockedByVehicleCollisionModel` (651210) stayed swapped with
what was tried, and `LoadAllCollision` (410e60, #770) wasn't tried. RenderWare's objects are stamped by an earlier compiler, build
9044, which may order these differently, though that isn't shown. baframe's six drafts aren't this at all: theirs is `mov ecx, eax`
then a load through `ecx` or `eax`, one register with no index, and those bytes are the same in both exes too.
