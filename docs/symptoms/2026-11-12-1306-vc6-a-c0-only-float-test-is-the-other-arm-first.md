# VC6: a float test on C0 alone, jumping past the first arm, is the condition the other way round

Family: floats

**Symptom:** a RenderWare draft has `if (a != K && x < c) { A } else { B }` and compiles under VC6 to `fcom c;
fnstsw ax; test ah, 5; jp B`, where the original has `fcom c; fnstsw ax; and eax, 100h; je B` with A laid out first.
The two differ only for a NaN: the original's goes to A. Seen in `_rxD3D9VertexShaderDefaultLightingCallBack`
(761170, d3d9vertexshader.c), the spot light cone test (`cosAngle < 0.999f`).

**Try:** the test written for B, with B first: `if (a == K || x >= c) { B } else { A }`. VC6 keeps the same block
order (A after the test, B at the jump's target) and gives `and eax, 100h; je`, as 2026-11-12-1227 has `>=` compile.
`!(x >= c)` in the original order gives the same bytes; the swapped arms read more naturally, so that form is the one
kept. Look at which of the two instruction forms the original has before choosing between `<` and `!(>=)`.
