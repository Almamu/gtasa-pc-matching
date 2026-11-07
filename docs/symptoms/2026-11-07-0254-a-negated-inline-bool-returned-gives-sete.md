# Returning a negated inline bool gives sete, and duplicates a block elsewhere

Family: flow

**Symptom:** `xor al, al; xor ecx, ecx; test al, al; sete cl; mov al, cl` at a return, where the original returns
`mov al, 1` or `xor al, al` straight from the comparison; the same function also copied a small join block (a test and a
`CVector` copy) into the arm before it, which the original reaches with a `jmp`. `COccluder::ProcessLineSegment`, from
Android's `return !IsPointInsideLine(...);` with `IsPointInsideLine` inlined.

**Try:** `if (IsPointInsideLine(...)) return false; return true;`. Both differences went at once, and the `LinesUsed++`
after it became `inc byte ptr` instead of a load, `inc` and store (#308).
