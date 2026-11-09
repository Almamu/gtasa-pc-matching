# A bool into a one-bit field of a dword gives setne and movzx

Family: classes

**Symptom:** the original sets a bit of `CPed::m_nPedFlags`' second dword with `cmp ecx, ebp; setne cl; movzx edx, cl;
shl edx, N; xor; and; xor`, and Android's `pPed->m_nPedFlags.bGetOutUpsideDownCar = (ScriptParams[1] != 0);` gives
`xor edx, edx; cmp; setne dl` with no `movzx` (cases 2548, 2550, 2599 of `ProcessCommands2500To2599`, 47a760). An
`if`/`else` assigning `TRUE`/`FALSE` gives two branches with `or`/`and` instead.

**Try:** convert to `bool` first: `= (bool)ScriptParams[1];` (so do `(Bool8)(x != 0)` and `(x != 0) ? true : false`). A
`bool` comparison stays an `int` 0/1 and is shifted straight into the field; a `bool` value is built in a byte and
widened.
