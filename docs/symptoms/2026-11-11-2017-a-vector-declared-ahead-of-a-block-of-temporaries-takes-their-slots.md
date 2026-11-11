# A vector declared ahead of a block of temporaries takes their slots, leaving the argument's for a later float

Family: locals

**Symptom:** the frame is 4 bytes bigger than the original's, and two later locals sit in each other's places: the
original keeps one component of a `CVector` local in the slot an earlier block's `CVector` temporaries used, and a
float computed from it in a dead argument's slot (the argument is in a register by then), where cl puts the component
in the argument's slot and gives the float a slot of its own. Seen in `CTaskComplexBeInCouple::ControlSubTask`
(684930, #263): `CVector pedToTarget = m_pPed->GetPosition() - pPed->GetPosition(); pedToTarget.z = 0.0f; float
pedPedDistSqr = pedToTarget.MagnitudeSqr();`, after an `if` block passing `CVector(-fOffset, 0.0f, 0.0f)` or
`CVector(fOffset, 0.0f, 0.0f)` to `SetTargetOffset`. Declaring the float earlier, the offset as literals and one to three
valued dead locals didn't move it.

**Try:** declare the vector ahead of the block, with no initialiser, and assign it where Android declares it. Both
`CVector pedToTarget;` alone and with `float pedPedDistSqr;` beside it matched. It isn't Android's form, so it's tagged
(#1814). Like [2026-11-11-1537](2026-11-11-1537-stack-slots-are-shared-by-scope-not-liveness.md) and
[2026-11-11-1400](2026-11-11-1400-a-local-set-before-an-arguments-last-use-gets-its-own-slot.md), it's where a
declaration starts, not where the value is live, that decides which slots cl lets it share.
