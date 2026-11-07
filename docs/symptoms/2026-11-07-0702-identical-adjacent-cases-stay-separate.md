# Identical adjacent cases stay separate

Family: flow

**Symptom:** the switch has a `je` for each of two consecutive values, where ours has a range check (`cmp eax, 2BCh; jge`). Two
`case` labels sharing a body do that in `CTaskComplexMedicTreatInjuredPed::CreateNextSubTask` (`65a990`).

**Try:** write both cases out in full, as Android has them: they're tail-merged into the one block afterwards.
