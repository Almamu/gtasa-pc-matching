# DotProduct inlined sums differently from the same sum written out

Family: floats

**Symptom:** in `CPedAttractorManager::IsApproachable` (`5ea220`, #235) the original's second dot product sums z, x, y.
With the first written as `d = -DotProduct(n, vv)`, `DotProduct(n, vPedPos) + d` gives z, y, x, and so does every
`DotProduct` with its terms in another order tried as a local inline; `d + (n.x * vPedPos.x + n.y * vPedPos.y +
n.z * vPedPos.z)`, the header's own sum written out, gives the original's z, x, y. The order of one dot product's terms also
moved the others'.

**Try:** the original negates the first product and adds it (`fchs`, then `fadd st(1)`): `float d = -DotProduct(n, vv);`
then `d + (...)` written out. The third, `DotProduct(n, w)` after `w.z = 0.0f; w.Normalise();`, still loads `w.z` before
`n.z` in its z term (the original loads `n.z` first) whichever way the operands, terms and forms go, so the function is a
draft 2 bytes off. Same family as #454.
