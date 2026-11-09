# A switch with no default, when the default case reloads the result's stack slot

Family: flow

**Symptom:** a switch whose cases each assign `p = new CX(...)` has, in the original, a default case that is only
`mov esi, [esp + N]`: it reloads the slot the `new` results go through, and each case ends with its own
`mov [esp + N], -1; mov esi, eax; jmp` instead of sharing one. Ours has `xor esi, esi` for the default and merged case
ends, and the function comes out shorter. Seen in `CCarGenerator::DoInternalProcessing` (`6f34d0`, #62), where Android has
`default: pNewVehicle = NULL; break;` after the heli, plane and boat cases.

**Try:** drop the default case, so the variable is left as it was. PC's source had no default there.
