# A byte loaded ahead of a branch comes from a test in both terms of an `||`

Family: flow

**Symptom:** `test eax, eax; mov al, [ecx + 2Ch]; je L`, with `test al, al` on both sides of the branch and a bare `ret` between
them, in `SetIfIplIsRequiredReducedBB` (404690). Android's nested `if`s with `return`s, the same `if`s setting the flag on each
side, and a `?:` in the condition all leave the byte's load after the branch or the flag's store in two places.

**Try:** both tests in one condition: `if ((entityAreaCode != 0 && pIplDef->interior) || (entityAreaCode == 0 &&
!pIplDef->interior))`. It matched as written.
