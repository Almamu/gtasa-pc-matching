# A zero register in a big switch's prologue is a local initialised to zero

Family: locals

**Symptom:** the original's prologue has `xor ebp, ebp` and `xor ebx, ebx` before the jump table, and its cases push
`ebp` for `false`/`NULL`/`0` and compare with it, where yours keeps `CurrCommand` in `ebp` and uses immediates. One case
then reads `ebx` without setting it (`ProcessCommands2500To2599`, 47a760, case 2587's `pVehicle`), and a loop counter
starts from `ebp` with no `xor` of its own (case 2522's `add ebp, 20h` / `cmp ebp, 4D80h`).

**Try:** find the variables whose first value is that zero. `CVehicle *pVehicle = NULL;` at the top of the function (with
2587's `else pVehicle = NULL;` dropped, as the original leaves `ebx` alone there) gave `xor ebx, ebx`, and case 2522's
Android loop written `while (PickupIndex < NUMPICKUPS && !bPickupFound)`, the index test first, gave `xor ebp, ebp`: `cl`
hoists the counter's `0` into the prologue and reuses the register as its zero everywhere else. Initialisers on locals that
every case assigns before use change nothing.
