# A retry written as `continue` stops cl hoisting a loop's table addresses

Family: loops

**Symptom:** The original indexes a table by a parameter on every pass (`[ebp*8 + table]`, the index in `ebp` and the
byte parameter kept in `bl`), where cl hoists `&table[i][0]`, `&table[i][1]` and a second row address into registers
before the loop and reloads the parameter from the stack.

**Try:** Fold an inner retry loop into the outer one. `CAERadioTrackManager::ChooseIdentIndex` (4e94c0) had
`do { do { pick } while (reject); check duplicates } while (dup);`; writing the reject test as
`if (reject) { bDuplicateTrack = TRUE; continue; }` inside the one `do`/`while (bDuplicateTrack)` matched at once.
