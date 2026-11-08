# A clamp that tests its upper bound twice is MAX(lo, MIN(hi, x))

Family: floats

**Symptom:** a clamp of a float to `[-4, 4]` compares against the upper bound, then against the lower one, then against the
upper bound again before picking the value: `fld [4.0]; fcomp [x]; jnp L1; ...fcomp -4...; L1: fld [4.0]; fcomp [x]; jp`.
`CMaths::Clamp`, `CMaths::Min`/`Max` in either nesting and a written-out ternary all test the lower bound first or once.
Seen in `CPacketVehicleUpdate`'s fill (`45b730`, three in a row for `m_vecMoveSpeed`) and `sub_45b170` (`[0, 4]`, `[0, 3]`).

**Try:** the macros from `Maths.h`, `MAX(-4.0f, MIN(4.0f, x))`: the inner `MIN`'s test is folded away in the arm where it
gave the bound, and redone in the other. Both functions matched. `MIN(1000.0f, health)` written the same way didn't match
where `CMaths::Min(1000.0f, health)` did, so the two kinds sit side by side in one function.
