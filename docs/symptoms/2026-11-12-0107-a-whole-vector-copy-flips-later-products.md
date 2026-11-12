# A whole-vector copy flips the operand order of later products

Family: floats

**Symptom:** every product with one vector local loads the other operand first (`fld st(2); fmul [v.x]` or
`fld [t]; fmul [v.x]`, where the original has `fld [v.x]; fmul st(3)` and `fld [v.x]; fmul [t]`), whichever way round the
products are written, and moving the local's declaration changes nothing. The local was filled member by member
(`n.x = cp.GetNormal().x; n.y = ...; n.z = ...;`).

**Try:** copy the whole vector in one assignment (`n = cp.GetNormal();`, for an `RwV3d` or a `CVector` alike):
cl then loads the copied vector first in each product. `FxInfoGroundCollide_c::GetValue` (4a7100) went from 28 bytes to
15 with that alone, and matched once Android's bracket-free products followed (2026-11-11 p2e).
