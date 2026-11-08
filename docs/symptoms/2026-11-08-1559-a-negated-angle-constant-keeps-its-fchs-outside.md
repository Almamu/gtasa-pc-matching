# A negated degrees-to-radians constant keeps its fchs outside the product

Family: floats

**Symptom:** the original multiplies a member by `PI / 180` (one constant, `0x3c8efa35`), then by the control value and
any other factor, and only then `fchs`: `fld [lock]; fmul [PI/180]; fmul [yaw]; fmul st(1); fchs`. Android's
`m_fYawControl * (pHandling->fSteeringLock * -PI / 180.0f) * ...` folds the sign into the constant (no `fchs`), and
`-(pHandling->fSteeringLock * (PI / 180.0f) * m_fYawControl * x)` moves the constant after the yaw. Seen in
`CPlane::ProcessControlInputs` (`6cadd0`, #279), and in `CPlane::PreRender`'s elevator angle (`6c94a0`).

**Try:** negate the parenthesised product: `m_fYawControl * -(pHandling->fSteeringLock * PI / 180.0f) * fSteerMult`
matched, as did `-(m_fYawControl * (lock * PI / 180.0f) * x)` and `-(lock * PI / 180.0f) * yaw * x`; `lock * PI /
180.0f` folds to one multiply by `PI / 180`.
