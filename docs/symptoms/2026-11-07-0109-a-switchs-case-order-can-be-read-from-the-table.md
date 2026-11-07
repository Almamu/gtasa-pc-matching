# A switch's source order can be read from its blocks, not from the enum

Family: flow

**Symptom:** `try-func.py` reports `data at 85f070 differs: 0000f041 against 00000c42` for a run of float constants and `$L8640
is at 5621d5, the original's at 5621ed`, though the code looks the same, in `CWanted::ReportCrimeNow`. Android's cases are in
enum order. In `CWanted::SetWantedLevel` and `SetMaximumWantedLevel` every `mov` is one case out, and `case 0` is the last block.

**Try:** cases come out as blocks in source order, and the jump table is by value, so read the order off the table's targets in
address order and write the cases that way, with those that share a block together. `ReportCrimeNow` then matched: `HIT_PED`,
`HIT_COP`, `STAB_PED`, `STAB_COP`, `SHOOT_PED`... The two level switches take `WANTED_CLEAN` last.
