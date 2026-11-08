# A macro clamp around an inlined clamp tests twice, with a dead store

Family: calls

**Symptom:** an inlined clamp (`__ftol2`, then `setle`/`dec`/`and` for the `MAX(r, 0)` and `cmp r, 7; jl` for the `MIN`)
is followed by tests that can't change anything: `cmp ecx, 7; jge L; test ecx, ecx; jge L; xor ebp, ebp; jmp` for a lower
bound, or `cmp ecx, 7; jge L; jle L; mov edi, 7; jmp` (a dead `mov`) for an upper one, and at `L` the same clamp computed
again into another register. Android's `FindXRegionForCoors(x)` alone gives only the first clamp. Seen in
`CPathFind::MarkRegionsForCoors` (`44db60`, #25), where each of the four region indices comes out like this.

**Try:** clamp the inline's result again with the macro, constant first: `MAX(0, FindXRegionForCoors(Coors.x - Range))`
and `MIN(NUM_PATH_MAP_AREA_X - 1, FindXRegionForCoors(Coors.x + Range))`. The macro evaluates the inline twice, and `cl`
shares the `__ftol2` but not the clamp. That matched. `MAX(F(x), 0)` / `MIN(F(x), 7)`, variable first, test the other way
(`jle` to the 0) and didn't.
