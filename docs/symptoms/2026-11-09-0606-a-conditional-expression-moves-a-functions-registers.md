# A conditional expression moves the whole function's registers

Family: locals

**Symptom:** a `uint8` set from a `bool` with `x = cond ? A : B;` compiles to the right `neg / sbb / and / add`, but the
mask is built in another register (`mov ebx, [eax+310h] / mov edx, 1 / shl edx, cl / and ebx, edx` for the original's
`mov ebx, 1 / shl ebx, cl / and ebx, [eax+310h]`), and the registers differ all through the rest of the function. In
`CAutomobile::SetDoorDamage` (`6b1600`) it was 381 bytes off, and the other shapes tried (a switch as Android has, the
inline's operands either way round, `>> i & 1`) changed nothing.

**Try:** an `if`/`else` with an assignment in each arm (`if (IsCompDamageModelAvailable(index)) Status = DT_DOOR_BASHED;
else Status = DT_DOOR_MISSING;`) gives the same `neg / sbb` and the original's registers everywhere: the function matched.
Setting `B` first and `A` under an `if` didn't.
