# A temporary copied into a CVector needs an assignment

Family: locals

**Symptom:** the original stores `a - b` to one stack slot with `fstp` and then copies it to another with `mov`, while
`CVector v = a - b;` builds it in place.

**Try:** declare it first and assign, as `CVector vDiff; vDiff = a - b;`, in `CTaskComplexWalkAlongsidePed::ControlSubTask`.
Separately, `vec = target - ourPos` in `CTaskComplexPartner::CreateNextSubTask` went through two stack slots until the
explicit `CVector2D::operator=` and the reference-returning `operator*=` that Android has were added, both in one change.
