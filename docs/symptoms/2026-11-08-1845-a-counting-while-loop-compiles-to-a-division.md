# A counting while loop compiles to a division

Family: loops

**Symptom:** a guard and one unsigned division where you'd expect a loop: `cmp ecx, 3e8h; jb skip`, then
`mov eax, 10624dd3h; mul ecx; shr edx, 6`, with the quotient added to one member and the quotient times 1000 to another,
as in the taxi fares at the top of `CPlayerInfo::Process` (`56f967`).

**Try:** Android's loop is fine as it is: `cl` 13 turns `while (Difference >= 1000) { Score++; TaxiTimer += 1000;
Difference -= 1000; }` into exactly that guard and division, with no loop left. So does `if (Difference >= 1000) { Score
+= Difference / 1000; TaxiTimer += Difference / 1000 * 1000; }`, with other registers, so try both; neither gave
`Process`'s registers, where `Score` is in `ebx`.

**Update (2026-11-13, mrank):** with the rest of `Process` as it is now, the while loop gives `Process`'s registers too
(`Score` loaded into `ebx` ahead of the `mul`, `ebx` reloaded with `100h` after the stores) and the function matches;
its three statements give the same code in any order. The `if` form still loads `Score` after the `mul`, into `eax`,
in either statement order. cl 13's scheduler runs after the allocator (its `sched` lines name the registers), so that
late load was waiting on `eax`, not on the scheduler's priorities.
