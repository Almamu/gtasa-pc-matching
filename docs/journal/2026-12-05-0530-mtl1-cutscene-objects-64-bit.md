# 2026-12-05: cutscene actors and props missing at random on the 64-bit ports (sa_modern#5198)

**Done.** The user (Mac, Metal) saw cutscenes with nobody in them and none of their props, such as Sweet's kitchen
scene with the fridge (`sweet1b`), and different things missing on different tries of the same cutscene. The cause
is in the game's code on every 64-bit build, not in Metal. `CCutsceneObject` has a union of `int32 m_boneIndex` and
`RwFrame *m_pFrame`, and its constructor clears `m_boneIndex`. On PC both are 4 bytes, so that clears the pointer.
On a 64-bit build it clears only the low half. The high half keeps whatever the object pool slot's previous object
left there, so `IsAttachedToMatrix()` (`m_pFrame != NULL`) is true for an object attached to nothing.
`CCutsceneMgr::SetupCutsceneToStart` then neither places it at its animation's first key nor lets the animation move
it, so it stays where it was made, away from the camera. A fresh game's pool is zeroed memory, which is why short
test runs never showed it. A pool slot reused after some play holds an old object's bytes, and which slots those are
changes from one try to the next.

The constructor now clears the whole union (`m_pFrame = NULL`) under `GTA_PORT`. `AttachToBone` clears it before it
stores the bone's index, so `m_pFrame` reads that index as PC's 32-bit union does. PC's code stays in the `#else`, and
the matching builds are unchanged.

**How it was found.** Headless on the Mac, a test-only addition to the scene hook (`GTASA_SCENE_CUTSCENE`, which loads
and starts a named cutscene after the scene is set; not committed) played `sweet1a`, `sweet1b`, `sweet2a` and
`sweet3a` on Metal, with and without the user's `gta_sa.set` and save, at noon and at night, and before and after
sa_modern#5182's background shader compile. Every actor and prop drew, and the Linux port's Vulkan build drew `sweet3a` the
same. So no draw path failed, and the user's "random" pointed at memory. A test-only change to `CPool::New` that
fills each new slot with 0xA5 (`MTL1_POISON`) made every cutscene object vanish in `sweet1b`, both on the Mac's Metal
build and on the Linux port's x86-64 Vulkan build. With the fix and the same fill, they all draw. A scan of `src/`
for other unions of a pointer and a narrower integer found no others.

**Before and after** (Metal, `sweet1b` at 5, 10, 15 and 20 s, pool slots filled with 0xA5): before, the kitchen alone;
after, Sweet, Smoke, Ryder, CJ, the fridge and the table, as in a fresh game. Frames: the wiki's
`images/cutscene-objects-before.png` and `images/cutscene-objects-after.png`.

**Learned.** The user's `gta_sa.set` made the hook's new game miss the intro cutscene's skip (the hook then moved the
camera while `INTRO1A` was still playing), which looked like this bug at first. Starting from the user's save avoids
it. A pointer-sized union written through a 32-bit member is a 64-bit equivalence point, like the file handles and
the bone matrices on the Port-fixes page.
