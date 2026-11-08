# An early return keeps a switch's result in its register

Family: flow

**Symptom:** a `ControlSubTask` that returns `m_pSubTask` unless a `switch` changes it has `call; mov ebx, eax` falling into the
shared `pop edi; pop esi; mov eax, ebx; pop ebx; ret` for its last case, where cl gives every case its own copy of the epilogue
returning `eax` (4 bytes short, and every `je` to the end off by 2). Android's `if (in a vehicle) { switch ... } return
pReturnTask;` does that. Seen in `CTaskComplexCarDrive::ControlSubTask` (`645240`).

**Try:** turn the outer `if` round into an early return, `if (!pPed->m_pMyVehicle || !pPed->m_nPedFlags.bInVehicle) return
pReturnTask;`, with the `switch` after it. It matched. An `if`/`else if` chain in place of the `switch`, a `default: break;`, and
a `return` inside either case didn't.
