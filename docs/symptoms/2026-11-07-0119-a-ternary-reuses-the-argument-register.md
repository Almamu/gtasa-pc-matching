# A `? :` on two loads swaps eax and edx with an `if`

Family: locals

**Symptom:** in `WaterCreatureManager_c::TryToExitGroup`, Android's `pLeader = p->m_pLeader; if (pLeader == NULL) pLeader = p;`
gave `mov eax, [esp + 4]; mov edx, [eax + 0x1c]; test edx, edx; jne; mov edx, eax`, where the original has the argument in edx,
the member in eax, and `je` over `mov edx, eax`. `pLeader = p; if (p->m_pLeader) pLeader = p->m_pLeader;` was 182 bytes away.

**Try:** `pLeader = p->m_pLeader ? p->m_pLeader : p;`, which matched, with no extra local. Assigning to the argument matched
too, but needs one.
