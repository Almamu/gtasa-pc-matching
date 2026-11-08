# Brackets keep a three-factor product's order when one factor is in a register

Family: floats

**Symptom:** the original multiplies a register-held local by two memory operands in source order (`fld 1.1` early, then
`fmul [mass]`, `fmul [gravity]`), and every unbracketed order of `fB * m_fMass * gravity` gives `fld gravity; fmul
mass; fmul st(1)`, the local last, with the local kept on the x87 stack until after the call. Seen in
`CPed::ProcessBuoyancy` (`5e1fa0`, #23), where `fB` is 1.1 or 1.8.

**Try:** `(fBuoyancyConstant * m_fMass) * gravity` (or `(m_fMass * fBuoyancyConstant) * gravity`) gives the original's
order: `cl` 13 reassociates the unbracketed chain but keeps the brackets. `gravity * (...)`, a local for the product or
`GetMass()` instead of the member didn't help with what was left (one `push` scheduled before the last `fmul`).
