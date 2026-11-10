# A constant moved into a register early in a branch is that branch's first statement

Family: order

**Symptom:** the original loads a branch's result constant into the register that holds the result
(`mov ebp, 19h`) among the branch's first instructions, before the stores of a call's arguments. Ours does it after
the call, as the branch's last instruction. This moves the stack-adjust and every local's offset after it.

Seen in `CEventKnockOffBike::CalcForcesAndAnims` (`4b0020`, #36), whose `nAnim = ANIM_...;` comes last in each of the
hit-direction branches in Android's source.

**Try:** put the assignment first in the branch: `nAnim = ANIM_STD_HIGHIMPACT_LEFT;`, then the `SetMoveSpeed` and
`ApplyMoveForce` calls. `CalcForcesAndAnims` matched with this in five branches, plus two other changes:
- an `if` chain on the vehicle type rather than a switch (the original tests `BIKE`, 9, before `CAR`, 0);
- the force multiplier set to its default first and overridden for a BMX, rather than a ternary (the original loads
  the default before the BMX test).
