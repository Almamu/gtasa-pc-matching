# CPool::GetIndex adds, and some copies read the flags as [index + flags]

Family: locals

**Symptom:** every inlined copy of the vehicle pool's `GetIndex` (11 in `asm/`, `06572EC3h` for the divide by
`sizeof(CHeli)`) ends in `add eax, edx`, where Android's `(index << 8) | m_aFlags[index]` gives `or`. With `+`,
`CPools::GetVehicleRef` (54ffc0) matches, reading the flag as `movzx eax, byte ptr [ecx + edx]` (flags first). Two copies
read it as `[edx + ecx]` (index first) and are one byte off: the out-of-line `CPool<CVehicle, CHeli>::GetIndex` (424160,
`CPool_CVehicle__handleOf`) and `CRemote::TakeRemoteControlledCarFromPlayer` (45ae80). It's the same turn as
`CPool::Delete`'s `lea` (2026-11-06-2259-pool-delete-lea-operands.md).

**Try:** `+` in `Pool.h` for the `add` (#49). For the operand order nothing found yet: the `+`'s operands swapped, `|`,
`index * 256`, an unsigned index, a local for the flag or for `m_aFlags`, `GetJustIndex`, `index[m_aFlags]`, dividing the
byte difference by `sizeof(S)`, and passing the result straight to the call all leave it. `try-func.py` on the
`?GetIndex@?$CPool@...` symbol that cl emits from any caller compares the out-of-line copy at 424160 directly.
