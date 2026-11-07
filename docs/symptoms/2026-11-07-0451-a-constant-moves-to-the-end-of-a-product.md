# A constant moves to the end of a product

Family: floats

**Symptom:** the original computes `fld ThrowForce; fadd 1.0; fmul 0.4; fmul fSpeed`, but `(ThrowForce + 1.0f) * 0.4f * fSpeed`
and `0.4f * (ThrowForce + 1.0f) * fSpeed` both come out as `fadd 1.0; fmul fSpeed; fmul 0.4`: `cl` moves the constant factor
of a chain of multiplications to the end (`CProjectileInfo::AddProjectile`, the thrown grenade's upward speed).

**Try:** keep the constant in its own bracket with the term it multiplies, on the other side of the variable:
`fSpeed * ((ThrowForce + 1.0f) * 0.4f)` gave the original's order and matched. Compare
`*a-statement-break-stops-constants-folding*`, where a bracket didn't help and two statements did.
