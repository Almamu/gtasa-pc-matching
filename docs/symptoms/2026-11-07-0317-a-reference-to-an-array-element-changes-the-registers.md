# A reference to an array element changes the register allocation

Family: locals

**Symptom:** the whole function has `this` and a loop counter in swapped registers (`ebp` for `edi`), and a slot more spilled,
though every instruction is otherwise the same.

**Try:** index the arrays directly instead of through Android's reference locals: `CEventHitByWaterCannon
event(aPoints[Point], aSpeed[Point]);` and `aSpeed[Point].x` for `const CVector &vWaterSpeed = aSpeed[Point]` and
`vWaterPos` (`CWaterCannon::PushPeds`, 7295e0, #313). Declaration order, scoping the loop variables and a `continue` for the
outer `if` changed nothing.
