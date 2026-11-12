# A level of a recursive static written out by hand is a call in the original source

Family: calls

**Symptom:** under VC6 a draft written for cl 13 has a recursive static's first level, or a small helper, pasted into
its callers (a macro, or the body copied in), and VC6 then inlines a different set of helpers than the original: a
static the original keeps out of line (`WorldSectorStreamGetSizeActual`, babinwor.c 762440) is inlined into every
caller and dropped, or a caller is a few dozen instructions long.

**Try:** Android's calls. VC6 `/Ob2` inlines one level of a recursive static by itself, so where the original shows
`PlaneSectorStreamGetSize`'s body inside `PlaneSectorStreamWrite` and `RpWorldStreamGetSize`, the source calls
`PlaneSectorStreamGetSize(planeSector, world, flags)`. In babinwor.c, Android's static `WorldSectorStreamGetSize` (in
place of a macro), `PlaneSectorStreamGetSize` called from `PlaneSectorStreamWrite`, and its static `WorldFindSize`
called from `RpWorldStreamWrite` gave the SDK object's call counts exactly (two out-of-line calls of
`WorldSectorStreamGetSizeActual`, both in `RpWorldStreamWrite`), and nine drafts matched.

Two more Android forms were needed there: each size in its own local before the `RwStreamWrite*` call
(`RwInt32 normalSize = sizeof(RpVertexNormal) * worldSector->numVertices;`), which makes VC6 compute the size before
loading the pointer, and `_rpWorld`'s fields set in Android's order (`format` first). `RwV3dScale(..., -1.0f)` stays,
as the original multiplies by -1 where Android's negations give `fchs`.

See also [2026-11-12-0056](2026-11-12-0056-vc6-a-cl13-written-out-macro-can-be-what-stops-its-callers-inlining.md).
