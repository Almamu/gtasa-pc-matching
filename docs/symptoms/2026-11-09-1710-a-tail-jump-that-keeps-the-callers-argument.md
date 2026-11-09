# A tail jump that keeps the caller's argument in place

Family: calls

**Symptom:** a short member function ends in `jmp` to a `__thiscall` callee that takes one stack argument, without pushing
it again (the callee's `ret 4` pops the caller's argument), where yours has `mov eax, [esp + 4]` / `push eax` / `call` /
`ret 4`. Seen in `CVehicle::PickUpEntityWithWinch` (`6d3cd0`), which passes its `CEntity *` on to
`CRope::PickUpObject`.

**Try:** put the index in a local first, as Android does: `Int32 RopeIndex = CRopes::FindRope((UInt32)this + 29);
CRopes::aRopes[RopeIndex].PickUpObject(pToBePickedUp);`. With the `FindRope` call written inside the subscript cl pushes
the argument again; with the local it jumps, and the function matched.
