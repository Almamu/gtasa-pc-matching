# The order of an || keeps a float on the stack

Family: floats

**Symptom:** the original keeps a float local on the x87 stack through its compares (`fcom`, and `fcomp` on the last), and yours stores it
to the frame and reloads it for each.

**Try:** swap the `||` so that the float's compare comes first. `Fx_c::AddWheelGrass` has `distSqr > 8.0f * 8.0f || pPlayerVehicle == NULL`, where
Android has them the other way round. With the float last, one path never reaches its last use, so it can't be popped there.
