# A loop counter incremented first in the body keeps a register

Family: locals

**Symptom:** a `while (Tests < 8 && f(...)) { ...; Tests++; }` loop keeps `Tests` on the stack (`mov eax, [esp+N]`,
`inc eax`, `cmp eax, 8`, `mov [esp+N], eax`) and enters the loop with a `jmp` over alignment padding, where the original
has the counter in `ebx` (`xor ebx, ebx`, `inc ebx` right after the call's `test al, al`, `cmp ebx, 8`), and the two
other values the call takes (a float and a bool) swap between registers and the stack. Seen in
`CCarCtrl::WeaveForOtherCar` (426350, #27).

**Try:** increment first: `while (Tests < 8 && f(...)) { Tests++; ... }`. That matched at once. A `for` loop with a
`break` and moving the declaration didn't change anything.
