# How an empty first case ends decides the table

Family: flow

**Symptom:** a jump table that starts at 1 (`dec eax; cmp eax, 4`) where the original's starts at 0 with a slot to the end
(`cmp eax, 5`), or the reverse.

**Try:** Check how the cases end. Measured on 13.00.9466 with a small test, at `/O2 /Gy /GX /MT`. With five cases from 1,
`case 0: break;` gives the same bytes as no `case 0`. Ending every case with `return;`, `case 0: return;` first, keeps the
slot for 0.
