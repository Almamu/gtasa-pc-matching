# cl drops a NULL test of a pointer it has just read through

Family: flow

**Symptom:** the original tests a pointer against NULL (`test eax, eax` / `je`) right after reading a member through
it, and cl leaves the test out, so the function is a few bytes short. Seen in `_rpMatFXD3D9VertexShaderAtomicDualRender`
(`816a80`, #341): `uvAnim` is `&matFXData->data[rpSECONDPASS].data.uvAnim`, at offset 0, so it's the `matFXData` whose
`flags` were just compared, and the original's `if (uvAnim != NULL)` before `_rpD3DVertexShaderSetUVAnimMatrix` is
gone in cl's code. That function's SDK object is stamped 48 build 9044.

**Try:** nothing found. A cast of `matFXData` in place of the member's address, the `if` written the other way round,
and the test moved after the `if`/`else` that sets `uvAnim` all lost the test the same way. It's 4 bytes, and the
registers just after it differ as a result; the rest of the function matched.

**Under VC6 (rwp2b, 2026-11-12):** VC6 drops the test too, and the fix is to read the flags through the material's
data pointer again instead of through `matFXData`: `if ((*MATFXMATERIALGETDATA(instancedData->material))->flags !=
rpMATFXEFFECTDUALUVTRANSFORM)`. VC6 still shares the load with `matFXData`, but no longer treats `matFXData` as
dereferenced, so the `uvAnim != NULL` test stays, and the draft went from 1448 bytes to 6 (registers).
