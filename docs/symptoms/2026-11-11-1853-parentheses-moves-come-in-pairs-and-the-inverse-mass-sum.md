# Parentheses moves come in pairs, and the inverse-mass sum's quotients take them

Family: floats

**Symptom:** a store, a copy into a by-value argument or an argument address (`mov edx, esp`) one or two instructions
off around x87 code near a `CrossProduct(...).MagnitudeSqr()` or a `Multiply3x3` + vector sum, with nothing in its own
statement moving it (the 2026-11-11-1230 integer-instruction family). Seen in `CAutomobile::ProcessControl` (6b1880,
the hydraulic damping's turn offset copied its x after its own store), `CVehicle::ProcessBikeWheel` (6d73b0,
`mov edx, esp` after the cross product's three pops), `CVehicle::UpdateTractorLink` (6e0050, ApplyForce's y copied
early) and `CHeli::SearchLightCone` (6c58e0, the top vertex's stores).

**Try:** the parentheses search (`/home/owner/.cache/gtasa-pc/helpers/nveh/pg.py`, which also wraps declarations'
initialisers and multi-line right-hand sides, and only unwraps groups that are a whole argument or right-hand side),
then pairs by hand: one wrap can move the difference and another undo it, so a single-step greedy can stop short.
ProcessControl went 22 → 7 bytes with `fYRotationDampForce = (fYRotationSpeed * fYRotationDampForce -
fYRotationSpeed);` and matched only with that one taken back out and the line before's initialiser wrapped instead,
`(fYRotationResistance / (1.0f + ...))`; wrapping both was 41. The inverse-mass sum `1.0f / (1.0f / m_fMass +
CrossProduct(...).MagnitudeSqr() / m_fTurnMass)` matched ProcessBikeWheel with both quotients in parentheses and
UpdateTractorLink with either quotient or the whole right-hand side (ProcessWheel and UpdateTrailerLink didn't move).
SearchLightCone matched with `float alphaTop = (0.1f + ... * 0.15f);`, CCarGenerator::CheckIfWithinRangeOfAnyPlayers
(6f2f40) with a CVector of written-out coordinates `(nX / 8.0f)`, each in parentheses, where `GetX()` was 4 bytes off.
