# `and eax, 4100h; jne` and `and eax, 100h; je` tests against fZero

Family: flow

**Symptom:** a RenderWare function tests floats against `fZero` as `fcomp dword ptr [fZero]`, `fnstsw ax`,
`and eax, 04100h`, `jne` to a block placed after the rest of the function, and takes an absolute value as `fst tmp`,
`fcomp [fZero]`, `fnstsw ax`, `and eax, 0100h`, `je` past `fld tmp; fchs; fstp tmp`. An else-if chain of
`if (x <= 0)` gives `test ah, 41h; jp` with the blocks in source order, and `fabs` or `0 > d` give other code.
Seen in MatrixOrthoNormalize (7f1930, bamatrix.c, #362).

**Try:** for the tests, nest the conditions the other way round, `if (x > 0) { ... } else { degenerate }`: cl 13 gave
`and eax, 4100h; jne` to the else block, which it put after the rest, as the original has. `if (0 < x)` loads the
zero first instead (`fld [fZero]; fcomp x; test ah, 5`). For the absolute value, `if (!(d >= 0)) d = -d;` gave
`and eax, 100h; je` and the `fchs` in memory; `if (d < 0)` gave `test ah, 5; jp`. The function still differs elsewhere,
so this is a draft's finding, not a match.
