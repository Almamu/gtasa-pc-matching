# Assignments at the top of each branch keep a variable in memory

Family: locals

**Symptom:** a value set in every arm of an if/else-if chain and used after it (a switch on it, a test) lives in a stack
slot in the original, and the original stores it (`mov dword ptr [esp + N], 4`) and a second one (`mov ebx, 31h`) as the
first thing in each arm; ours keeps the first in a register, gives the zero constant another one, and every slot after it
moves. Seen in `CTaskSimpleKillPedWithCar::ProcessPed` (`6564a0`, #257), whose Android text sets `iPedPushDir` and
`eHitType` at the end of each arm.

**Try:** move the assignments to the top of each arm (and of the inner run-over block), with the commonest value as the
declaration's initialiser (`eWeaponType eHitType = WEAPONTYPE_RAMMEDBYCAR;`, which `cl` hoists above the first test as the
original's `mov ebx, 31h`). That took it from 65 differing instructions to 20 and the right size; the rest was a parentheses
fix. Related: [set a flag where the original stores it](../decompiling.md) (#1720).
