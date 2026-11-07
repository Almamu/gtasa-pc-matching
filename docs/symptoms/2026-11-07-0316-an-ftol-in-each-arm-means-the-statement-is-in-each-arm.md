# An `__ftol2` in each arm means the statement is in each arm

Family: flow

**Symptom:** both arms of an `if` end in `fld st(0)`, `call __ftol2`, `mov [esp + 14h], eax` and `fild`, and only the `fsubr` after
them is shared, as in `CEscalator::Update`. One statement after the `if` compiles to one copy of that.

**Try:** write the statement in both arms, each with its own local: `float s = StepShift + change; StepShift = s - (Int32)s;`. `cl`
merges only the last instructions. Android's `StepShift -= (Int32)StepShift` after the `if` writes to the member too early here.
