# A `test` with no jump after it is two equal arms

Family: flow

**Symptom:** the original has a `test` whose flags nothing reads, between the pushes of a call:
`mov cl, [esi + 0x30]; push edi; test al, cl; push 0x2c5; mov ecx, esi; call`.

**Try:** an `if` with two identical arms. They're merged after the compare is generated, so the compare stays:
`if (m_bIsDriver) return CreateSubTask(X, pPed); return CreateSubTask(X, pPed);`
(`CTaskComplexCopInCar::CreateFirstSubTask`). A `?:` with equal arms is folded at once and leaves nothing.
