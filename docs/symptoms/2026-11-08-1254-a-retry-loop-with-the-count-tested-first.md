# A retry loop whose count is tested once ahead of it

Family: loops

**Symptom:** a retry loop keeps its "still to make" count in a register, tests it once before the loop
(`cmp esi, edi; jle end`) and then only `cmp edi, 0Ch; jge end; inc edi` at the top, where Android's
`for (; Tries < 12 && NumToCreate > 0;) { Tries++; ...}` reloads the count from the stack and tests it every time
(`CPopulation::GeneratePedsAtAttractors`, 615970; `PopulateInterior`, 616470, with 25 tries).

**Try:** put the count first, `while (NumToCreate > 0 && Tries < 12) { Tries++; ... }`. In `PopulateInterior` the `Tries++`
also had to come after the loop body's locals (`CVector PedCoors; CNodeAddress Node1, Node2;`), whose `0xffff` store
the original schedules ahead of the increment.
