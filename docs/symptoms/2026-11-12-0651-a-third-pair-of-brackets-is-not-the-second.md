# A third pair of brackets is not the same as two

Family: floats

**Symptom:** `x = ((v - w).Magnitude());` and `x = (((v - w).Magnitude()));` compile differently under cl 13: redundant
brackets don't stop counting at one extra pair. In `CCollision::ProcessSphereTriangle` (416ba0) a second pair round the
first edge case's `fFinalDistance = (sphere.m_vecCentre - vec1).Magnitude();` took the draft from 211 to 132 differing
instructions (stack offsets aside, with its four sibling sites bracketed too), and a third pair at that one site to 123.

**Try:** when a parentheses search keeps a bracket round an expression that already has one, try one more before moving on;
say in the comment if a kept form has more than one redundant pair, as that is unlikely to be the original's text.
