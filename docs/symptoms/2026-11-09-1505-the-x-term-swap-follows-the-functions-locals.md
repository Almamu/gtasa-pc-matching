# The swapped x term of a squared distance follows the function's locals, not the expression

Family: order

**Symptom:** the one in [2026-11-08-1213](2026-11-08-1213-the-x-term-of-a-squared-distance-loads-its-factors-swapped.md):
`(A - p->GetPosition().x) * (A - p->GetPosition().x) + (B - ...y) * (B - ...y)` loads the x term's two `GetPosition()`
pointers the other way round (2 bytes). Rewriting the expression doesn't reach it, but things elsewhere in the function do.
In `CCarCtrl::SteerAICarWithPhysicsTryingToBlockTarget_Stop` (428990, #27) an unused `int32 zzz = 0; zzz++;` added
anywhere in the function, even after its last statement, made it match; in `SteerAICarWithPhysicsTryingToBlockTarget`
(4335e0) the same statement broke the form that matched. Changing `CPlaceable::GetPosition()` to an if/return (or to a
ternary of pointers) also flipped it in several functions at once, both ways: across the 529 drafts of the units that use
`GetPosition()`, the if/return form fixed 7 (422620, 513be0, 54ba60, 565300, 5a1980, 6123a0, 71afc0) and broke 6 matched
functions (42a630, 53f9a0, 53fa70, 707b40, 71fa40, 7295e0), so Android's ternary stays.

**Try:** drop a local that Android keeps but the asm never stores. Both carctrl functions matched that way:
`SqrDistToTarget` written straight into the `if`, and `_Stop`'s `SqrSpeedUs`/`SqrSpeedPlayer` written into their
`if`s (neither value is kept in the original). Locals that are stored, or declaration order and scope, changed nothing.
Still open: `FindPercDependingOnDistToLink` (422620), `SteerAICarTowardsPointInEscort` (4336d0) and
`GetAIHeliToAttackPlayer` (42f3c0), whose Android locals are all used.
