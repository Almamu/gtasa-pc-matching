# VC6 orders a matrix product's sums as the original when each product is bracketed

Family: floats

**Symptom:** a RenderWare matrix product built with VC6 adds each element's three products in another order than the
original and loads the other operand of some of them first, whatever order the source writes the terms in
(`_rwD3D9MatrixMultiplyTranspose`, 7ca6c0, 109 bytes; see 2026-11-12-0026-vc6-orders-a-float-sums-terms-itself).

**Try:** bracket every product, `dst->_11 = (a->right.x * b->right.x) + (a->right.y * b->up.x) + (a->right.z * b->at.x);`
and, for the translation row, `(…) + (…) + (…) + b->pos.x` with no brackets round the three products' sum: that matched
7ca6c0 outright, in any order of the three terms. Bracketing the whole sum of products as well is 91 bytes off. The same
search took `MatrixMultiply` (7f12f0) from 89 to 32 bytes, but there each element wanted its own bracket shape and order
(a per-element coordinate search, build/rwp2c/mmcd.py on the rwp2c worktree), and the skin plugin's one-bone blends
(7ca240, 7ca330) from 135 to 78 bytes together; none of those reached a match, so the rule isn't simply "bracket every
product".
