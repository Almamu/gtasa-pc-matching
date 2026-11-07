# A bool assigned only constants is threaded away

Family: flow

**Symptom:** the original has no slot or register for a flag and jumps straight to the two places that test it, where the
source has a bool. Ours has an extra stack slot, or a `shr`/`and` of the bitfield, and the test is still there.

**Try:** assign it only `true` and `false`, as `else if (flag) b = true;` rather than `b = flag;`: `cl` then threads each assignment's
jump to the right arm and the bool disappears. A `?:` in the condition doesn't do this and needs a slot. It works the other
way too: where a test survives that the threading would remove, the value isn't a constant there.
`CRenderer::RenderEverythingBarRoads`'s bUnderwater and `CRenderer::ScanSectorList`'s bPriorityEntity show both.
