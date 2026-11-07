# Two statements keep two float constants apart

Family: floats

**Symptom:** `angle = angle * 180.0f / PI * 0.05f * timeStep` and the same with the terms moved around load one folded constant,
where `BreakObject_c::Update` has `fmul radToDeg`, `fmul timeStep` and `fmul 0.05`, three multiplications in that order. `cl`
reassociates a chain of multiplications within an expression, and `(a) * (b * 0.05f)` didn't help.

**Try:** split it where the original's constants are separate: `angle = angle * 180.0f / PI;` then `angle = angle * timeStep *
0.05f;`, which matched. A named local for the first half matched as well.
