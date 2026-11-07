# An unset local reads a stack slot

Family: locals

**Symptom:** a branch ends in `mov ecx, [esp + N]` into a register that only ever holds small constants, and ours has a `xor` before the loop. CPedGeometryAnalyser::ComputePedHitSide reads the slot its float temporary went to.

**Try:** drop the local's initial value. `int iDir;` with no `= 0` gave the same bytes, as the compiler is free to give an unset variable whatever's handy. Android's source had initialised it.
