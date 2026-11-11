# Parentheses round the fade drop a dead value with fxch, fstp

Family: floats

**Symptom:** under a fresh result on top of the FP stack, the original drops a dead value with `fxch st(1)` /
`fstp st(0)` where ours has `fstp st(1)`, two bytes that shift the rest of the function (the unsolved row on
`CBirds::Render` in decompiling.md). In `CShadows::StoreStaticShadow` (`70ba00`) the dead value is `MaxDist * 0.75f`,
shared by `if (!(Dist < MaxDist * 0.75f))` and `ShadowStrength = 1.0f - (Dist - MaxDist * 0.75f) * (4.0f / MaxDist);`,
and it was 86 bytes off (a local for it, other orders and 1 to 7 unused locals had changed nothing).

**Try:** parentheses round the whole right-hand side of the statement that uses the shared value last,
`ShadowStrength = (1.0f - (Dist - MaxDist * 0.75f) * (4.0f / MaxDist));`: it matched, and `StoreShadowForVehicle`,
which needs `StoreStaticShadow`'s body in the file, still matched. The same kind of parentheses took
`CShadows::StoreRealTimeShadow` from 43 bytes to 7 (round `ATan2(...) * (180.0f / PI)` twice and round
`ShadowDisplacementX * 2.5f`) and `RenderStoredShadows` from 588 to 89 (round the `0.5f - Dot * (1.0f / ForwardSqr) * 0.5f`
of a macro). Parentheses round a macro's arguments, rather than a statement's whole right side, changed nothing in
`CClouds::RenderBottomFromHeight`.
