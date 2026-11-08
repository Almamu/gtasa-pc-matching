# A two-case switch whose cases share a body is an if / else if chain

Family: flow

**Symptom:** the original tests `-1` first and falls into that case's body, which jumps into the next case's body when a
flag is set: `cmp eax, -1; jne L1; test [flag]; jne Lshared; ...; L1: cmp eax, 12fh; jne end; Lshared: ...`
(`CTaskLeanOnVehicle::ProcessPed`, 6648c0, #259). Android's `switch` with the shared code in both cases, and the same `switch`
with a fall-through, put the `12fh` body first and the `-1` case after it.

**Try:** Android's code as `if (x == -1) { if (flag) A else B } else if (x == 12fh) A`: `cl` tail-merges the two copies of
`A` into the layout above. A `switch` of three values in the same function (`currAnimId`, 12fh to 131h) compiled to
`sub`/`dec` where the original compares each: an `if` chain there too. `&&`/`||` forms (`x == -1 && !flag`, then
`x == -1 || x == 12fh`) test `-1` twice.
