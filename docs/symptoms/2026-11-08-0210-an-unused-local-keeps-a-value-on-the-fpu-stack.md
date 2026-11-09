# An unused local keeps a value on the FPU stack

Family: floats

**Symptom:** a squared length is built from a stack copy of x: the original does `fsub; fst [x]; fmul [x]` and adds
`y*y` and `z*z` to it, where cl does `fstp [x]`, then `fld`s something else first and reloads x later
(`CWorld::TriggerExplosionSectorList`, `567750`, `CVector vecDistance = pPhysical->GetPosition() - vecPosition;
float fDistance = vecDistance.Magnitude();`).

**Try:** look for a local Android has that nothing reads, and keep it. Android's
`CVector vecPhysicalPosition = pPhysical->GetPosition();` just before, unused and compiled out, gave the original's
`fst` and matched; without it every other try (a written-out `Sqrt`, other statement orders) stayed off.
