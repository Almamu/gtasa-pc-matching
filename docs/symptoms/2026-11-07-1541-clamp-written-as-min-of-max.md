# A clamp that tests the lower bound first, with the constant loaded

Family: floats

**Symptom:** the original clamps with `fld -1.0; fcomp x; test ah, 41h; je` to a `-1` store laid out after the `+1` one,
then `fld 1.0; fcomp x; test ah, 5; jp` to the copy of `x`, laid out last. Android's `MIN(MAX(x, -1.0f), 1.0f)` loads `x`
first, and every hand-written ternary tried (`-1.0f > x ? -1.0f : (1.0f < x ? 1.0f : x)`, the same with `<=` and the arms
swapped) gets the compares but puts the blocks in another order. Seen in `CPed::CalculateNewVelocity` (`5e4c50`, #23), before
both `ASin`s.

**Try:** `MIN(1.0f, MAX(-1.0f, x))`, with the repo's `MIN`/`MAX` macros: compares and block order matched. The other
orders of the two macros, and `CMaths::Min`/`Max`, were all further off.
