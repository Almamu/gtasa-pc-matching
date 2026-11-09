# A model test or a cheat and its wheel tests: `a || b && (c)`

Family: flow

**Symptom:** the original jumps from the model test (`cmp cx, 21Bh; je`) straight to the block the whole condition
guards, skipping the four wheel tests, where yours tests the cheat after the model and then the wheels either way.
`CAutomobile::ProcessControl` (`6b1880`, #273), twice, from Android's
`(GetModelIndex() == 539 || CCheat::IsCheatActive(CCheat::BACKTOTHEFUTURE_CHEAT)) && (wheel 0 on water || ...)`.

**Try:** without the parentheses round the first two tests, `GetModelIndex() == 539 || CCheat::IsCheatActive(...) &&
(...)`: the vortex (539) counts as on water whatever its wheels touch. The second copy (the static-frames reset) also
lost Android's `bOnWater` helper and became its plain if/else. Same family as `a && b || c` (2026-11-07-1814).
