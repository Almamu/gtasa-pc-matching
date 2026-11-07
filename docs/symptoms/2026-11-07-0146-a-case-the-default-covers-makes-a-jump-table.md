# A case that returns what the default does can make a jump table

Family: flow

**Symptom:** the original compares a short switch one value at a time (`cmp eax, 1` / `je`, `cmp eax, 2` / `jle`,
`cmp eax, 4` / `jg`), and ours has a `dec eax`, `cmp eax, 3`, `ja` and a jump table. Android's
`CCustomCarPlateMgr::GetMapRegionPlateDesign` has four cases (1 to 4), one of which (2) returns the same as the default.

**Try:** leave out the case that only repeats the default, and put cases with the same result together
(`case VEGAS: case DESERT:`). With three values cut into two ranges, `cl` compares; with four in a row it makes a table. Three
separate cases that each return gave a `dec`/`sub` chain instead.
