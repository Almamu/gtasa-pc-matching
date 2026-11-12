# Brackets in a helper's return schedule its inlined copies' integer loads

Family: order

**Symptom:** in a run of inlined copies of a small same-file helper (`int InterpValInt(int a, float m1, int b, float
m2) { return a * m1 + b * m2; }`), a few copies load their second `movzx`/`mov [esp], reg` one slot earlier or later
among the `fild`/`fmul`s than the original's, and which copies differ moves when another helper's shape changes (a
local or not).

**Try:** brackets round the products inside the helpers' returns, `return (a * m1) + (b * m2);`, in each helper in
turn and in pairs. `CColourSet::Interpolate` (55f870) matched with InterpValInt and InterpValFloat bracketed (29
bytes off with neither, 16 with InterpValInt alone); the helpers' own out-of-line copies still match. Bracketing all
four helpers was worse (8 bytes), so try the subsets.
