# The first step of a loop that steps at its end comes before the branch to it

Family: loops

**Symptom:** the game increments an index and a pointer before testing the `if` that guards a `do`/`while`, and increments
them again at the bottom of the loop. The callee-saved registers the loop needs are pushed inside the `else` and popped before
the join. Android's loop, with the steps at the top of its body, gives one step at the top in cl, and `ebx` and `ebp` pushed in
the prologue. Seen in `CHandObject::PreRender` (`0059ecd0`).

**Try:** take the first step before the `if` and put the steps at the end of the body:
`int32 index = m_boneIndex + 1; pMatrix++; if (...) ... else do { ...; index++; pMatrix++; } while (...);` (#205).
