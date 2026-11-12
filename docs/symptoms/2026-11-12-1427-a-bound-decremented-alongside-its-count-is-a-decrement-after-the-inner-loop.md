# A loop bound decremented alongside its count is a decrement after the inner loop

Family: loops

**Symptom:** a compaction loop (remove an element, shift the rest down) differs from its first iteration on, all in
registers: the original keeps `NumPoints - 1` in a register of its own, decrements it together with `NumPoints` after
the shifting loop (`dec ebx; dec edi; dec ecx`), stores `NumPoints` back to its argument slot and reads `Points` from
its slot each time; the draft, with Android's `NumPoints--;` ahead of `for (C3 = C2; C3 < NumPoints; C3++)`, keeps
`Points` in a register and everything after it differs. Seen in `CWorldScan::ScanWorld` (72cae0).

**Try:** shift with `C3 < NumPoints - 1` and decrement after the loop:
`for (C3 = C2; C3 < NumPoints - 1; C3++) { ... } NumPoints--; C2--;`. The outer loop's `C < NumPoints - 1` then shares
the bound, and the first 0x170 bytes matched (2284 to 1764 bytes off). The asm's order of the decrements against the
loop is the evidence, so it isn't a FAKEMATCH, but say where it differs from Android's source.
