# One shared case body is a range compare

Family: flow

**Symptom:** a `test; jl; cmp; jg` range check where the original has a jump table, or the reverse.

**Try:** Write the cases out or list them together. Measured on 13.00.9466 with a small test, at `/O2 /Gy /GX /MT`. `case 0:
case 1: case 2: case 3: return 1;` alone gives the range check, and `case 0: return 1; case 1: return 1; ...` a table whose
entries all go to one block. The same goes with a `case 4:` of its own after it. It's only for that one range: with two,
`case 0: case 1: case 2: return 1; case 3: case 4: case 5: return 2;` gives the same table as writing the six out.
