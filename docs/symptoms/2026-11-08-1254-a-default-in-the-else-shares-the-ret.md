# A default set in an else shares the final ret

Family: flow

**Symptom:** a float function with early `return` clamps ends in one `ret` that two paths reach: the no-work path's
`fld 1.0` falls into the `ret` the unclamped value takes, which the clamp's `jp` also jumps to. Android's
`if (veh) { ...; return Mult; } return 1.0f;` gives each return its own `ret`, and a `Mult` that starts at `1.0f`, or an
early `return 1.0f` for the no-work path, both come out longer (`CPopulation::PedCreationDistMultiplier`, 6116c0).

**Try:** declare the result without a value, set it in an `else` and return it once at the end:
`float Mult; if (FindPlayerVehicle(-1, false)) { Mult = ...; if (1.0f > Mult) return 1.0f; if (1.5f < Mult) return 1.5f; }
else Mult = 1.0f; return Mult;`. That matched a draft that had stood since #852.
