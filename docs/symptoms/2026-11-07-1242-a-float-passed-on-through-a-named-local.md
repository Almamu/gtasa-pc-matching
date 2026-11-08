# A float passed on through a named local

Family: locals

**Symptom:** one call's float result goes to the next call as `fstp dword ptr [esp + 18h]`, `mov eax, [esp + 18h]`,
`push eax`, with one `add esp, 14h` after both calls, where ours stores it straight into the argument slot
(`add esp, 0Ch`, `fstp dword ptr [esp]`). Seen in `CTaskSimpleOnEscalator::ProcessPed` (`62f520`), where Android nests
`LimitRadianAngle(GetRadianAngleBetweenPoints(...))`.

**Try:** hold the inner result in a named `float` local and pass that. cl gives the local the slot of the function's own
argument, which is in a register by then.
