# A switch's first case block is laid out last

Family: flow

**Symptom:** the case blocks come in the wrong order although each block's code matches. In
`CVehicle::GetPlaneGunsRateOfFire` (`6d40e0`), each case sets `iMillisecs` and every block ends in its own copy of the
division and return; the original's order is 40, 80, 17, 45, 100, then 60 (the default, which 425, 487 and 497 share).

**Try:** with `default:` and its equal cases first in the source, cl puts that block last and the others in source order,
so the source order is the other blocks' order with the default at the top: `default, 425, 447, 476, 520, 464, 576, 487,
497, 548` matched. The jump table only says which cases share a block, not the order.
