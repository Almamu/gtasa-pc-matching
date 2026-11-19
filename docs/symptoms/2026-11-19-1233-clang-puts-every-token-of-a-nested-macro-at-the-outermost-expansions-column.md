# clang puts every token of a nested macro at the outermost expansion's column

Family: tools

**Symptom:** a read through an SDK-style slot macro, `*SLOT(x)`, has two columns when r15c compiles our text (the
`*` and the macro's name), where libGTASA has every instruction of it, the slot's address and the load, at one column:
the `*`'s. Likewise a written-out `CTimer::m_UserPause || CTimer::m_CodePause` gives a column per operand where
libGTASA has both loads and both branches (11 to 13 instructions) at one.

**Try:** a macro holding the whole expression, dereference included. r15c maps every token of a nested expansion,
the arguments too, to the column of the outermost macro, so the inner macro's own column disappears (mac2, #3432):

```cpp
#define RPANIMBLENDCLUMPDATAPTR(clump) (*RPANIMBLENDCLUMPDATA(clump))
CAnimBlendClumpData *pClumpData = RPANIMBLENDCLUMPDATAPTR(pClump);   // was *RPANIMBLENDCLUMPDATA(pClump)

#define TIMER_PAUSED (CTimer::m_UserPause || CTimer::m_CodePause)
#define TIMER_NOT_PAUSED (!CTimer::m_UserPause && !CTimer::m_CodePause)
```

Compared sites: 33 for `RPANIMBLENDCLUMPDATAPTR`, 18 and 6 for the env and spec map pipes' `ENVMAPPIPEDATAPTR` and
`SPECMAPPIPEDATAPTR`, 21 for the pause tests, 30 for the Fx `FX_DIV256`/`FX_DIV64`/`FX_DIV32767` unpacks, all on one
column. A negated test needs its own macro: the rows put its code at the condition's first column, where
`!TIMER_PAUSED` has it one column on (after the `!`). Under cl 13 the macro forms kept the bytes at all ~110 sites,
`!A && !B` for `!(A || B)` and the x87 Fx divides included. The names are invented and marked "real name unknown". One
macro's expansion having one column is [11-14-0248](2026-11-14-0248-a-macros-expansion-has-one-column-a-written-out-sum-has-one-per-operator.md).
