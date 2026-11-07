# A float initialised at its declaration is loaded first thing

Family: floats

**Symptom:** the original's function starts with `fld [fZero]` before its first test, and the early return pops it again
with `fstp st(0)`, where ours loads `0.0f` only where Android assigns it, after the early returns. Seen in
`FxInterpInfoFloat_c::GetVal(int, float, float)`, where Android has `float count;` and `count = 0.0f;` before the second
loop.

**Try:** `float count = 0.0f;` at the declaration. `cl` keeps it on the x87 stack from the top of the function, through
the early return (which pops it) and every loop, as the original does.
