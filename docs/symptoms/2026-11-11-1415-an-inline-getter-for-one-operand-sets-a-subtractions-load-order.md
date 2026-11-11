# An inline getter for one operand sets a subtraction's load order

Family: floats

**Symptom:** `a - b` of two fields of the same object loads `a` first where the original loads `b` first and subtracts
with `fsub st(0), st(1)` (or the reverse), and no spelling of the expression with the fields read directly changes it.
`CTaskSimpleSlideToCoord::ProcessPed` (66c4e0) loads `m_fCurrentHeading` (0x558) before `m_fDesiredHeading` (0x55c)
with `pPed->GetCurrentHeading() - pPed->m_fDesiredHeading`, 60 bytes off; the original loads the desired heading first.
It matched for a while only with the desired heading copied into a `const float` local first (FAKEMATCH #1053).

**Seen:** with Android's `float GetDesireadHeading() const { return m_fDesiredHeading; }` in Ped.h, Android's
`fHeadingDiff = pPed->GetCurrentHeading() - pPed->GetDesireadHeading();` matches, as do the same in one expression inside
`LimitRadianAngle`, `-GetDesireadHeading() + GetCurrentHeading()` and `pPed->m_fCurrentHeading - GetDesireadHeading()`.
Reading the subtrahend as the field (`GetCurrentHeading() - m_fDesiredHeading`, or both fields) gives the 60 bytes
whatever the minuend is. So it's the inlined getter on that one operand that turns the order round, the same way a named
temporary does in docs/symptoms/2026-11-11-0000-commutative-load-order-follows-the-accesses-before-an-operands-first-use.md.

**Not the same everywhere:** `GetMoveSpeed()` for `m_vecMoveSpeed` changed nothing in `CVehicle::SpecialEntityCalcCollisionSteps`
(#1162), `CPhysical::ApplyCollision` (#1153) or `CBoat::AddWakePoint` (#1590), whose swapped operands are products in a
dot product or a squared distance.

**Try:** where Android calls an accessor and our source reads the field (often because our header lacks the accessor),
add Android's accessor and use it before reaching for a local. A new declaration in Ped.h moves the #1602 pad in
PedGroup.cpp, so say so in the PR.
