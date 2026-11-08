# A callee's body lets a by-reference local share an argument slot

Family: locals

**Symptom:** the frame is 4 bytes bigger and every stack offset below one slot is off by 4. The original passes `lea` of
a dead argument's slot (`lea eax, [esp + 0x70]` for `pEntity`'s home) as a `T *&` argument, and that slot also holds
another local of the function, while cl gives the referenced local a slot of its own at the bottom of the frame. Seen in
`CWorld::RepositionOneObject` (`569850`): the three inlined copies of `FindGroundZFor3DCoord` pass their `TestEntity`
to `CWorld::ProcessVerticalLine(..., CEntity *&refEntityPtr, ...)`, and the original keeps it in `pEntity`'s slot with
`ObjectHeight`. Moving `ObjectHeight` to function scope, and `TestEntity` first or into a block of its own in
`FindGroundZFor3DCoord`, changed nothing.

**Try:** compile the callee's body above the caller. `ProcessVerticalLine` is a draft (rewritten bytes) that sat in
`#ifdef NONMATCHING`; taking the `#ifdef` away, so cl sees its body in the matching build too, matched
`RepositionOneObject` at once, and every accepted function in `World.cpp` still matched. The draft's own asm is still
the one linked, as it's recorded `nonmatching`.
