# A flag reused by a second loop stays in memory

Family: locals

**Symptom:** a byte flag lives in a stack slot in one loop, and in the next loop the original keeps "the same" flag in a
register that it sets to a constant first (`mov bl, 1` ahead of the loop, `xor bl, bl` where it's cleared, `test bl, bl`
after the inner loop), with one more callee-saved register in use (an extra `push ebp`). Ours reads and writes the stack
slot in both loops and has a register less, so every register after it differs.

**Try:** give the second loop a flag of its own, initialised just before it. `CWanted::Update` (562c90) wrote Android's
`bHoleInList` again in the re-sorting loop; a separate `bool bNothingMoved = true;` there matched (476 bytes to 0).
Re-assigning the shared flag (`bHoleInList = true;`) just before the loop also matched.
