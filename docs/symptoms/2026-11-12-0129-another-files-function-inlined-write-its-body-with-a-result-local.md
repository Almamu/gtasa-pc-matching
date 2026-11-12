# Another file's function inlined in place

Family: calls

**Symptom:** the original has another function's body where ours calls it: `CPopulation::AddDeadPedInFrontOfCar` (612cd0)
makes the two three-argument `CCamera::IsSphereVisible` calls (the inverse matrix, then the mirror's if
`m_bMirrorActive`) that the two-argument `IsSphereVisible(posn, radius)` makes, while PC's Camera.h declares that one out
of line (420d40) and other callers call it. The second call's result is tested with `cmp al, bl` (bl zero).

**Try:** write the body in place with its returns as assignments to a local, as an inlined `return` merges them:
`if (A) b = true; else if (m_bMirrorActive) b = B; else b = false; if (b) ...` matched; `A || (m_bMirrorActive && B)`
was 336 bytes off. It's a FAKEMATCH (#1858) as long as the header has no inline for it.
