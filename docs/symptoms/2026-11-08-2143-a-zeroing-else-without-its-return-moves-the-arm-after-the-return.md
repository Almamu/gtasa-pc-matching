# An `else` that zeroes a value tested just after needs no `return`

Family: flow

**Symptom:** the original lays an `else` arm out after the function's `return true`, jumping back to the test after the
`if`, and the arm's own failure path stores 0 and falls into the shared `return false`; ours keeps the arm in line.
`CPhysical::ApplySoftCollision(CEntity *, ...)` (543890) has Android's `else { fImpulseMagnitude = 0.0f; return false; }`
before `if (fImpulseMagnitude != 0.0f) { ...; return true; } return false;`. Swapping the arms, copying the tail and an
early return didn't move it (#1005).

**Try:** drop the `return false` from the `else`: with only `fImpulseMagnitude = 0.0f;` cl threads that path straight to
the `return false` past the test, and the function matched.
