# A bit field tested twice stays in a register

Family: locals

**Symptom:** `mov eax, [flags]; shr eax, 8; and eax, 1`, then a `je`, and further on a `test eax, eax` of the same value. It looks
like a local, but `const bool` gives `and cl, 1` and `const uint32` moves the other registers. Seen in
`CTaskAllocatorKillThreatsDriveby::AllocateTasks` (`69cc30`).

**Try:** no local. `if (!p->bFlag || other) { if (p->bFlag) ... else ... }` reads the bit field twice and `cl` keeps the first read.
