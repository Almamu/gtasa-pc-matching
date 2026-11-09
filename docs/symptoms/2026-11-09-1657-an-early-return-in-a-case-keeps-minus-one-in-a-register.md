# An early return in a switch case keeps -1 in a register

Family: classes

**Symptom:** a function with a local that has a destructor (so an EH state at `[esp+N]`) starts its switch with
`or edi, 0FFFFFFFFh`, and one case compares with it (`cmp ax, di` for `m_DummySlot != -1`) and leaves through its own
`mov [esp+N], edi; jmp` to the destructor call, while the other cases break to the shared `mov [esp+N], 0FFFFFFFFh`. With
nested `if`s and `break` the case compares with an immediate (`xor eax, eax; mov ax, ...; cmp ax, 0FFFFh`) and is 2 bytes
shorter.

**Try:** `return` from the case: `if (m_DummySlot == -1) return; if (!AEAudioHardware.IsSoundBankLoaded(...)) return;`
in `CAEVehicleAudioEntity::AddAudioEvent(int, float)`'s train clack (`4f6420`, #137). The same function's wave splash
wanted its two tests as early exits too (`return` or `break` both matched), which gave the original's `test ah, 5; jnp`
for `fParam1 < AE_MIN_WAVE_STRENGTH` where `fParam1 >= ...` in one `&&` gave `test ah, 1; jne`.
