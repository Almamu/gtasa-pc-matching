# A float loaded before GetPosition's matrix test is the first operand

Family: order

**Symptom:** the original loads `m_fDiveAngle` (`fld [edi + 24h]`) between `test ecx, ecx` and the `jne` of an inlined
`GetPosition()`, then `fsin; fsubr [eax + 8]`, where `pPed->GetPosition().z - CMaths::Sin(m_fDiveAngle)` loads it
after the select. `CTaskSimpleSwim::ProcessSwimmingResistance` (`68a1d0`, #264).

**Try:** `-CMaths::Sin(m_fDiveAngle) + pPed->GetPosition().z` matched (no `fchs` comes out: it folds into the
`fsubr`). Putting the position into a local first, writing `fFootPos -= ...`, or a `sinf` call didn't.
