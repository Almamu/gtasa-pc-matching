# The comparison constant shows the operator

Family: flow

**Symptom:** a bounds check taken from Android compiles to `cmp al, 9` / `ja` where the original has `cmp al, 0Ah` / `jae`.
`cl` keeps the constant and operator as written, so `x > 9` and `x >= 10` don't come out the same. Android's code can also
carry a check the original doesn't have: `CGridRef::GetAreaName` and `GetArtistBugstarID` test `== 255` after `> 9`, which
`cl` didn't drop and which made the functions 3 bytes longer.

**Try:** read the operator off the asm. `if (grid_pos_x >= 10 || grid_pos_y >= 10) return 0;` with no `255` check matched both.
The order of two tests on the same value is kept too: `*pLine == '#' || *pLine == '\0'` in `CGridRef::Init`, the reverse of
Android's.
