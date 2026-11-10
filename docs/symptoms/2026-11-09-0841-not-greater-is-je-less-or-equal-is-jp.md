# `!(x > 0.0f)` is `test ah, 41h; je`, `x <= 0.0f` is `jp`

Family: floats

**Symptom:** a float test skips its block with `test ah, 41h; je` in the original and `test ah, 41h; jp` in yours, the
same compare otherwise. The two differ only for a NaN. `CAutomobile::ProcessAI` (`6b4800`, #273):
`if (GetMatrix().GetRight().z <= 0.0f) fCountScale *= -1.0f;`.

**Try:** `if (!(GetMatrix().GetRight().z > 0.0f))`. Writing `0.0f >= z` changed nothing.
