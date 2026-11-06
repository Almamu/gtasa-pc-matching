# Three floats going up the stack are a CVector

Family: locals

**Symptom:** a function's x, y and z sit in the wrong stack slots whatever you do with `float` locals. In
`CPointLights::GenerateLightsAffectingObject` the original has them at `0x1c`, `0x20` and `0x24`, going up, and three `float`s came
out going down, like `GetLightMultiplier`'s do in the original. Changing their names or declaration order changed nothing.

**Try:** a `CVector` local, with `Delta.x = ...` where the floats were. It took the three slots together, going up.
`Delta *= r` came out differently from three `Delta.x *= r` statements here, and the second is what the original has.
