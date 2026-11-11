# A callee's nested `return NULL` sets the register its inlined copies return in

Family: calls

**Symptom:** a small same-file function inlined twice into a caller comes out the same but for its result's register
(`eax` here, `ecx` in the original), and that change lets cl tail-merge two `GetPosition` copies the original keeps
apart, so the function is 0x1d bytes short. `FindPlayerCentreOfWorld` (56e250, #50), whose second
`FindPlayerVehicle(-1, false)` is inlined. Else-if chains, a `const` vehicle, locals and casts in the caller didn't move
it.

**Try:** the callee's shape. `FindPlayerVehicle` written with one condition, `if (pPed && pPed->m_nPedFlags.bInVehicle)
{ ... return m_pMyVehicle; } return NULL;`, in place of Android's nested `if (!bInVehicle) return NULL;`, compiles to
the same bytes for `FindPlayerVehicle` itself (56e0d0) and every other caller in player.cpp, and matched the caller.
