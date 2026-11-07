# An inline's own copy calls what its inlined form inlines

Family: calls

**Symptom:** the out-of-line copy of a header inline calls a second inline, while every place that inlines the first one
also inlines the second. `C2dEffect::Shutdown`'s copy at `4c57d0` calls `DESTROYATOMIC` (`sub_4C54E0`), while the 2d
effect plugin's destructor (`6fa880`) inlines `Shutdown` with `DESTROYATOMIC`'s `RpAtomicSetFrame`, `RwFrameDestroy` and
`RpAtomicDestroy` in it.

**Try:** nothing: that's what `cl` does with both as plain `inline`s in a header. Both matched from `2dEffect.cpp` with
Android's bodies. The copy that's called also says what the inner inline looks like: `sub_4C54E0` tests the atomic for
null, which Android's `DESTROYATOMIC` doesn't, and compares as matching with `if (pAtomic)` around its body (not accepted: it's filed under #92). The test changes nothing
where it's inlined after `Shutdown`'s own test.
