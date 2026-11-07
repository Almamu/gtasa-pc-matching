# The jump after a float compare says which way the source wrote it

Family: floats

**Symptom:** the same compare with another jump: yours has `test ah, 0x41; jne` where the original has `jnp`, or `jp` where it
has `je`, and the block layout around it differs by more than a jump.

**Try:** rewrite the condition's sense, as these aren't interchangeable. `test ah, 0x41; jnp` going to the "dead" branch is
`if (health <= 0.0f) A; else B;`, not Android's `if (health > 0.0f) B; else A;`: that alone matched
`CTaskComplexPolicePursuit::PersistPursuit`. `test ah, 0x41; je` on the way to the failure branch is a `>` in a `||`:
`if (dz > 2.0f || d2 > r * r) B; else A;`, not `if (dz <= 2.0f && d2 <= r * r) A; else B;`
(`CTaskComplexArrestPed::ControlSubTask`, `CreateNextSubTask`).
