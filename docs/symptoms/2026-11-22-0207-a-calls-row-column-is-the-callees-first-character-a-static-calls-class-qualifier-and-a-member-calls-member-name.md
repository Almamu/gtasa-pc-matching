# A call's row column is the callee's first character: a static call's class qualifier, and a member call's member name

Family: calls

**Symptom:** you count a call's column to place it on a libGTASA row, and it comes out a class name's length off.
r15c puts a call's row at the start of its callee expression. For `CClock::GetGameClockHours()` that is the `C` of
`CClock::`, not the function's name. For `p->m()` it is the member name `m`, not the `p`.

**Try:** count from the qualifier for a qualified call and from the member name for a member call. A probe compiled
with Android's r15c (`-O2 -g`, armv7 thumb, one tab of indent) shows it on one line:

```cpp
	return g(1) + CClock::GetH() + p->m();
```

The three `bl`s are at 5:9 (`g`), 5:16 (the `C` of `CClock`; `GetH` is at :24) and 5:36 (`m`; `p` is at :33). lds10
(#3769) used this on `CTimeCycle::CalcColoursForPoint` (5603d0). Row 732 has the hours' convert at :26, ahead of the
first add at :55, so the sum starts with `CClock::GetGameClockHours()`. With that order r15c gives libGTASA's 5484
bytes, and the old minutes-first order gives other code (TimeCycle.cpp:517-521). PC's bytes are the same either way.
lds10 saw the same thing in two other places. In `a || b` the first test is at the `||`: the early-out
`if (!pPed || !pPed->m_pWeaponClump)` of `RenderWeaponPedsForPC` is at 566:13, with `m_pWeaponClump` at :23. A
`switch(` on an expression puts the read at that expression's first character: CollisionPlugin's tag read at 120:9
fits `PC_Scratch[0]` or a cast, but not `pColTag->tag`. A member call's column is also how
[11-21-0117](2026-11-21-0117-a-member-calls-column-tells-if-p-f-from-bool-b-equals-p-f-which-puts-it-14-columns-later.md)
tells a condition from a declaration.
