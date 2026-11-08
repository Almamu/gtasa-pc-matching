# The x term of a squared 2D distance loads its two GetPosition() factors the other way round

Family: order

**Symptom:** `(A - p->GetPosition().x) * (A - p->GetPosition().x) + (B - p->GetPosition().y) * (B - p->GetPosition().y)`
comes out with the y term right and the two loads of the x term swapped: the four `GetPosition()` calls are inlined as two
pairs of pointers (`lea edi, [eax + 30h]` / `lea edx, ...`, then `ecx` / `eax`), and the original's x term loads the other
register of the pair first (`fld [edx]` ... `fld [edi]` against our `fld [edi]` ... `fld [edx]`, or `fsub [edi]; pop edi;
fld [esp+8]; fsub [edx]` against ours with the `pop edi` after both). 2 bytes, 8 with the `pop`. Seen in carctrl.cpp
(#27) in `SteerAICarWithPhysicsTryingToBlockTarget` (4335e0), `..._Stop` (428990), `SteerAICarTowardsPointInEscort`
(4336d0), `SteerAICarWithPhysics_OnlyMission`'s ram distance (436a90), and before them `FindPercDependingOnDistToLink`
(422620) and `GetAIHeliToAttackPlayer` (42f3c0). `CPad::StartShake_Train` (53fa70), where the four calls share one
diamond (four registers), matches with the same source shape.

**Tried, without a match:** the terms the other way round, `A - x` turned into `x - A`, extra parentheses round each
product, `CMaths::Sqr`, `CVector2D(...).MagnitudeSqr()` (stack temporaries), one local per difference, and
`DistSqr = x term; DistSqr += y term;`. Still open: all six are drafts.
