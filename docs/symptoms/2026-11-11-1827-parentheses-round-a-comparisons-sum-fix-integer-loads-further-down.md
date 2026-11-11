# Parentheses round a comparison's sum fix integer loads further down

Family: order

**Symptom:** two integer loads swapped far from any float code, such as `CEscalator::Update` (717d30) loading the loop
counter before `NumBiggerStepsNeeded1` for `NumNormalStepsNeeded + NumBiggerStepsNeeded1 + C` in its last loop, where
the original loads the member first. Every operand order and bracketing of that sum compiled the same.

**Try:** parentheses round arithmetic elsewhere in the function, including the sides of comparisons, which the earlier
searches didn't try: `if ((TheCamera.GetPosition() - SpriteCenter).Magnitude() < (SpriteSize + 20.0f))` at the top of
the function matched it. Parentheses round a call's arithmetic argument did the same for `CMenuSystem::DisplayGridMenu`
(5816e0, an `fadd` placed after a push: a `CRect` coordinate), `CCheckpoints::PlaceMarker` (722c40, the sum of squares
under `CMaths::Sqrt`) and `CBirds::Render` (712810, the fxch/fstp drop of the 2026-11-11-1629 file: `CMaths::Max`'s
`1.0f - ...` argument, not the whole right-hand side). A greedy that also wraps comparison sides, whole multi-line
right-hand sides and product terms is `/home/owner/.cache/gtasa-pc/helpers/nren/pg2.py`.
