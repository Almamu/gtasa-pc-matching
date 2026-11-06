# If and else blocks come in source order

Family: flow

**Symptom:** the same two blocks in the other order, with the jump into the second one inverted: ours `cmp [edx], ecx; jne`
to the else block, the original `je` to it. `CEntity::PruneReferences` from Android's `if (*pRef->ppReferenceAddress ==
this) { keep } else { remove }` laid out the keep block first, while the original has the remove block first.

**Try:** swap the blocks and negate the condition. `if (... != this) { remove } else { keep }` matched, as `cl` keeps the
`if` block straight after the test and jumps to the `else`.
