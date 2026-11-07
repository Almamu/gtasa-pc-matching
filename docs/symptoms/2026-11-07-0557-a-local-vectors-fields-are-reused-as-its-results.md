# A local vector's fields stay on the x87 stack if the results go back in them

Family: locals

**Symptom:** a frame 0x10 bytes too big, with a `CVector` local's `x` written back to memory in each branch, where the original
keeps it in `st(0)` through the branches and only stores it at the join. Every later `fstp` in the original goes to that
vector's slots.

**Try:** assign the results to the vector's own fields rather than to new floats. In `CQuadBike::ProcessControl` (`6cdcc0`)
Android's `fSpeedMultX = ... * TurnResistance.x` and `CMaths::Pow(fSpeedMultX, ...)` gave `sub esp, 0x48`, and
`TurnResistance.x = TurnResistance.x / (...)`, `TurnResistance.x = CMaths::Pow(TurnResistance.x, ...)`, for `y` too, gave the
original's 0x38 and its register use.
