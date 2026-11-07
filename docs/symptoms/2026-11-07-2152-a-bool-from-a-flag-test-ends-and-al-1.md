# A bool returned from a flag test ends `and al, 1` only through `?:` or an if

Family: flow

**Symptom:** a getter or a `return` of one bit ends `shr eax, N; and al, 1` (2 bytes) in the original, and ours ends
`and eax, 1` (3 bytes), with the rest the same. Seen in `CVehicleAnimGroup::RunSpecialLockedDoor`'s out-of-line copy
(`64e4a0`) and `CVehicleAnimGroupData::RunSpecialLockedDoor`'s (`64e4e0`) from `return (m_specialFlags & 0x20) != 0;`,
and in `CTaskSimpleWaitUntilPedIsInCar::ProcessPed` (`649700`) and `CTaskSimpleWaitUntilPedIsOutCar::ProcessPed`
(`649550`) from `return m_pTargetPed->m_nPedFlags.bInVehicle;` and `return !...bInVehicle;` (the second `not eax` where
the original has `not al`). `(m_specialFlags >> 5) & 1`, a `(bool)` cast and `== false` didn't change it.

**Try:** `return (m_specialFlags & 0x20) ? true : false;` (the getter), or the bit tested by an `if` with a return in
each branch: `if (m_pTargetPed->m_nPedFlags.bInVehicle) return true; return false;` (and `return false; return true;`
for the negation). In `SayJacked` and `SayJacking` (`6497a0`, `6497f0`), `return pPed->Say(...) != -1;` likewise gave
`xor ecx, ecx; setne cl; mov al, cl` where the original has `setne al`, and `return (pPed->Say(...) != -1) ? true : false;`
matched.
