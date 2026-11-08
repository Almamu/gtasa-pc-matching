# A base-class alias of a pointer costs a register

Family: locals

**Symptom:** the same code as the original but for registers, with yours keeping a constant (`1`) in `ebx`, `mov al, bl`
where the original reloads a flag it has just stored, and one more spill slot in the frame.
`CObjectPotentialCollisionScanner::ScanForObjectPotentialCollisionEvents` (`606890`).

**Try:** Android's `CEntity *entity = pObject;`, used for `GetUsesCollision()` and the line-of-sight calls, was the cause:
using `pObject` itself everywhere matched. Writing the condition, the move state or the timer test another way changed
nothing.
