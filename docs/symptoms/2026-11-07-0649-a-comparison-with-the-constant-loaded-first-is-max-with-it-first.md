# A comparison that loads the constant first is `Max` or `Min` with the constant first

Family: floats

**Symptom:** `fld 0.01; fcomp st(1)` or `fld 1.0; fcomp st(1)` with the variable already on the stack, where yours has
`fcom 0.01` with the constant as the operand. In `CHeli::ProcessFlyingCarStuff` Android has `CMaths::Max(fMag, 0.01f)` and
`CMaths::Min(x / 0.15f, 1.0f)`.

**Try:** swap the arguments, `CMaths::Max(0.01f, fMag)` and `CMaths::Min(1.0f, x / 0.15f)`. Android's compiler commutes them,
so its source doesn't say which came first.
