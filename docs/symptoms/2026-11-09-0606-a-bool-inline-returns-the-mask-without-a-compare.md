# A bool inline returns the masked value without a compare

Family: flow

**Symptom:** the out-of-line copy of a `bool` bit test is `mov edx, 1 / shl edx, cl / test [eax+310h], edx / setne al`,
and ours loads the field and `and`s it (`mov eax, [eax+310h] / ... / and eax, edx`) before setting `al`.
`CVehicleModelInfo::IsCompDamageModelAvailable` (`6a0720`) did this with Android's `return (flags & (1 << i)) != 0;`.

**Try:** `return flags & (1 << i);`, letting the `int` convert to `bool`: the copy matched, and the matched functions
that inline it (`SetDoorDamage`, `SetPanelDamage`...) still did.
