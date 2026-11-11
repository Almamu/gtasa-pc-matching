# Tangent edges in RwV3d structs and a cross product

Family: floats

**Symptom:** the original keeps four of a triangle's deltas in memory (`fstp dword ptr [esp + 48h]`, `[esp + 50h]`,
`[esp + 54h]`, `[esp + 5Ch]`, three apart as members of two structs) and stores one product (`[esp + 40h]`), where cl,
given separate `RwReal` locals, keeps them all on the FPU stack and its frame is 0x24 bytes smaller. Seen in
`_rpD3D9VertexDeclarationInstTangent` (`754e20`, #341).

**Try:** two `RwV3d` edges, `{pos.x difference, u difference, v difference}`, and `RwV3dCrossProduct(&cp, &edge1,
&edge2)`, testing `cp.x` and using `cp.y`: cl keeps a struct's members in memory, which brought the slots and the
products' order to the original's. `(RwReal)fabs(cp.x)` makes the compare with `1e-12f` a `dword` one, where
`fabs(cp.x)` alone compares against a `qword` constant. The index part still differs (it's a draft).
