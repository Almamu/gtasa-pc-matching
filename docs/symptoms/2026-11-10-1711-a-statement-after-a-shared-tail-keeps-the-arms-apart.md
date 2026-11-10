# A statement after the shared tail keeps if arms from merging

Family: flow

**Symptom:** the original's arms of an `if` chain jump into each other's last instructions (one arm pushes its own
arguments and `jmp`s to the other's `lea ecx; call AddAudioEvent`, another jumps into a whole run of the same
assignments), and one arm sits right before the join, where yours lays each arm out whole with its own copy and a `jmp`
to the join, and comes out longer. Seen in `CPed::KillPedWithCar` (`5f0360`, #237), where each arm ends in
`if (CLocalisation::KnockDownPeds()) AddAudioEvent(...);` and then `nHitType = WEAPONTYPE_RUNOVERBYCAR;`.

**Try:** move what follows the common code to before it, so the arms end the same way: `nHitType = ...` at the start of
each run-over arm, and no `nHitType = WEAPONTYPE_RAMMEDBYCAR;` where it still has that value from its declaration (the
original has no store for it there, as cl doesn't drop a redundant store to a local in memory). That took the function
from 0x1040 bytes to 0xfd0 against 0xfc0, with the arms' blocks and jumps as the original's. Asm that stores a value
before code it shares with another arm (`mov [esp+5Ch], 32h` ahead of the common `CVector * float`) says where the
statement was.
