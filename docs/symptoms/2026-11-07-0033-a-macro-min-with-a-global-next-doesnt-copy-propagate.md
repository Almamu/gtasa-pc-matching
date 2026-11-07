# A MIN macro keeps its value on the x87 stack where an inline spills it

Family: floats

**Symptom:** `CMaths::Min(0.5f, TotalGangStrength / 100.0f)` stores the value in a stack slot (`fstp [esp]`), compares against
the slot and copies it to the global through `mov edx, [esp]`, where `CPopCycle::UpdatePercentages` has `fst m_fPercGangs` and
reads the global from there on. A named local for the value gives the same slot.

**Try:** `MIN(0.5f, TotalGangStrength / 100.0f)`, from `Maths.h`. The expression is written twice, and the two copies become a
common subexpression that stays on the x87 stack, with nothing to propagate into later reads of the global. In the same way,
`FindNewPedType` nests `MAX(MAX(MAX(a, b), c), d)` and shows every inner comparison repeated, which `CMaths::Max` can't do.
Android's order of arguments doesn't carry over: this one has the constant first, at `fld 0.5; fcomp st(1)`.
