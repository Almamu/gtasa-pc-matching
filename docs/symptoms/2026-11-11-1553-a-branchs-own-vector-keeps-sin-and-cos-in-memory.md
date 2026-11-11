# A branch's own copy of a direction vector keeps the sine and cosine in memory

Family: locals

**Symptom:** the original stores `-sin` and `cos` twice before an `if` (`fchs; fst [esp + 1Ch]; fstp [esp + 2Ch]`, the
same for `cos`), uses the second copy in one branch and, in the other, rebuilds the vector in that copy's slot from the
first before passing it by value; yours stores one copy, keeps the stick in a `CVector2D` per branch and is 0x20 bytes
short. `CTaskSimplePlayerOnFoot::PlayerControlZeldaWeapon` (687c20, #264), where one `CVector vecDesiredDirection(-Sin,
Cos, 0)` served both the lock-on and the heading branches.

**Try:** declare the vector again in the second branch, `CVector vecDesiredDirection(-CMaths::Sin(fStickAngle),
CMaths::Cos(fStickAngle), 0.0f);` (or pass that expression straight to the call): cl CSEs the sine and cosine, keeps them
in memory for the branch, and gives its vector the outer one's slot. It matched with no other change.
