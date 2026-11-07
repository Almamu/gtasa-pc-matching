# A switch whose default walks the list with an unset index

Family: flow

**Symptom:** a jump table over `Value >> 14` (four cases) where case 0 returns, cases 1 and 2 return, case 3 masks the index
and jumps into a loop, and the default (never taken) jumps into the same loop after loading an unrelated stack slot.

**Try:** the loop is after the switch, not inside case 3: `case QUADSTRIS_EMPTY: return; case QUADSTRIS_QUAD: ...; return;
case QUADSTRIS_TRI: ...; return; case QUADSTRIS_INDEX: Index = Value & 0x3fff; break;` then `while (...)`, with `Index`
left unset on the default path. `CWaterLevel::MarkQuadsAndPolysToBeRendered` (`6e5810`) and `GetWaterLevelNoWaves`
(`6e8580`) matched this way (#287); in the second the quad and triangle cases are `if (Test...(...)) return true; return
false;`, which gives the original's `test al, al / setne al`.
