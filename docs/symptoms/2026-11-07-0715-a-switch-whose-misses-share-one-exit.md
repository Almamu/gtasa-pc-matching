# A switch whose misses share one exit

Family: flow

**Symptom:** a `switch` where every case is `if (a) return -1; if (b) return -1; return i;`, and ours merges the cases'
`mov eax, esi / pop / pop / ret` hits into one block while each miss gets its own `pop esi / mov eax, -1 / pop edi / ret`.
The original has the reverse: its own hit epilogue in every case, and every miss jumping to one `pop esi / or eax, -1 /
pop edi / ret` after the last case. Ours was 0x14 bytes longer. Seen in `CTheScripts::GetActualScriptThingIndex` (`4839a0`).

**Try:** `break` for each miss, with the one `return -1` after the switch that Android's version has anyway:
`if (ReferenceIndexOfThisThing != X.ReferenceIndex) break; if (X.bUsed == FALSE) break; return ArrayIndex;`. It then matched.
The compare there also had to name the local first (`cmp edi, ecx`) to get the original's operand order.
