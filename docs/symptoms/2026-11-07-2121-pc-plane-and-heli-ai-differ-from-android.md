# PC's plane and heli AI differ from Android's in a few constants

Family: game

**Symptom:** a byte or a constant of carctrl.cpp's plane and heli AI differs from Android's source while the code
around it matches.

**Try:** what the PC build has, from the asm: `SteerAIHeliTowardsTargetCoors` (42a630) and `SteerAIHeliToFollowEntity`
(42a750) pass `true` for `bSlowDownAtTarget` to `FlyAIHeliToTarget_FixedOrientation` (`push 1`); in
`FlyAIPlaneInCertainDirection` (423000) the roll multiplier `Mult` is a static `-1.0f` with no negation in the code, the
take-off turn allowance is `1.0f - (TakeOffSpeed * 1.2f - Speed) / (TakeOffSpeed * 0.5f)`, and `Speed < 20.0` compares
against a double; `FireHeliRocketsAtTarget` (42b270) tests `MISSILES` before
`NONE`. The AI reads a vehicle's own matrix through `m_pMat` with no `AllocateMatrix` (as `CPlaceable`'s const
`GetMatrix()`), and another entity's (`FindPlayerEntity`, a heli's target) through the allocating `GetMatrix()`.
