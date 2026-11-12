# VC6 puts Android's flat sums and store pairs in another order

Family: order

**Symptom:** a RenderWare function built with VC6 differs from the original only in the order of x87 loads in a sum of
products, or of two independent stores. `RwMatrixTranslate` (7f2450): `pos.x += t->x * right.x + t->y * up.x + t->z * at.x`
(Android) sums up and right first where the original multiplies at, then up, adds, then right; its POSTCONCAT case
loads `translation->x` first. `_rpMaterialChunkInfoRead` (74dcc0) stores the default surface properties at +0x10, +0x18,
+0x14 from Android's `ambient, specular, diffuse` order. `UVAnimWrite` (7cbb70) stores `flags = 0` after loading two
registers when Android sets `size` first.

**Try:** group the last two products, `a * b + (c * d + e * f)`, for each of x, y and z, and the SDK's own
`RwV3dAddMacro(&matrix->pos, &matrix->pos, translation)` for the three `pos.c = pos.c + translation->c` lines
(RwMatrixTranslate matched with both, 36 bytes off before). For stores of the same value, write them in address
order (`ambient, diffuse, specular`, as `_rpMaterialSetDefaultSurfaceProperties` in the same file does), and for two
initialisations, try them the other way round (`flags = 0; size = sizeof(RwUInt32);`).
