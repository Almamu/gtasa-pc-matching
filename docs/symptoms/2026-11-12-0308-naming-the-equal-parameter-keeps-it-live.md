# Naming the other of two equal values keeps a parameter live

Family: locals

**Symptom:** A temporary (an `int` stored for `fidiv`) goes into a dead parameter's stack slot where the original
gives it a slot of its own, and `esi`/`edi` are swapped around it.

**Try:** In a branch where two values are known equal (`if (X1 == X3)`), use the other one where the code passes it:
`CWaterLevel::SplitWaterTriangleAlongXLine` (6ecf00) passes `X3, Y3, P3` for its third vertex where Android has
`X1, Y3, P3`. Using `X3` keeps it live, so its slot isn't reused, and the whole function matched.
