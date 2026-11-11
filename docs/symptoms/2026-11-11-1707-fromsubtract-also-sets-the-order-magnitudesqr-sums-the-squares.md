# FromSubtract can also set the order an inlined MagnitudeSqr sums its squares

Family: floats

**Symptom:** a squared distance from Android's `CVector vDiff = a - b; ... vDiff.MagnitudeSqr()` (or
`(a - b).MagnitudeSqr()`) sums the inlined squares in another order than the original's (4 bytes or so), and a match
needed the sum written out in a chosen term order. Seen in `CTaskComplexGoToCarDoorAndStandStill::IsVehicleInRange`
(6458a0, the original sums z, x, y) and `CTaskComplexWanderGang::GetDistanceSqToNode` (669ff0, z, y, x in both
blocks), #1037 and #1131.

**Try:** the difference by `CVector vDiff; vDiff.FromSubtract(a, b);` and then `vDiff.MagnitudeSqr()`, as in
docs/symptoms/2026-11-11-1511-fromsubtract-for-operator-minus-turns-a-difference-s-load-order.md. Both matched. In
IsVehicleInRange the vehicle's position still has to be in a `const CVector &` first (passed straight to FromSubtract
it's 95 bytes off). It didn't help `Fx_c::AddBlood`/`AddWood` (#1587, 6 bytes either way) or the ped distance in
`CWeapon::TakePhotograph` (#1164, 4 bytes, though the object distance there matched with FromSubtract), and it made the
dot products of #1261 and #1719 worse.
