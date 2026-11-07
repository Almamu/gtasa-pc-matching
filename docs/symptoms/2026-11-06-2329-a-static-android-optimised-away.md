# A static that nothing writes, which Android's optimiser removed

Family: data

**Symptom:** the original reads a global in `.bss` that no asm file writes and branches on it, with an arm per value, where
Android's source has only the last arm. `Interior_c::Shop_PlaceEdgeUnits` reads `unk_bb3de4`, and has four calls where Android's
source has `unitId = 9`.

**Try:** declare a function-local `static` and write every arm, and `cl` keeps the read and the branches.
`grep -rlw <label> asm` shows whether anything writes it.
