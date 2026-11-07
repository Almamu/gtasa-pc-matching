# A jnp after a float compare is a <= in the source

Family: floats

**Symptom:** `fcomp [fZero]; fnstsw ax; test ah, 41h; jnp` where cl has `jne` for the same test, and the two branches' `new`s
are numbered in the other order in the EH table (`mov byte ptr [esp+6Ch], 0Ah` against `0Bh`). Seen in the
`CLOSE_DOOR_FROM_INSIDE` case of `CTaskComplexEnterCar::CreateNextSubTask` (`63e990`, #31), where Android writes
`if (pDriver->IsAlive() && pDriver->m_nHealth > 0.0f) LeaveCar else LeaveCarAndDie`.

**Try:** the other test and the other order: `if (!pDriver->IsAlive() || pDriver->m_nHealth <= 0.0f) LeaveCarAndDie else
LeaveCar`. `<=` is the compare that jumps on `jnp` (only one of C0 and C3 set), and the EH states follow the `new`s' order in
the source.
