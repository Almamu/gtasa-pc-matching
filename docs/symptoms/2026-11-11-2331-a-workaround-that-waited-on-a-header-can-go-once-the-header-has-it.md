# A workaround that waited on a header or another function can go once that lands

Family: tools

**Symptom:** a FAKEMATCH tag, or its issue, says the natural form needs something that wasn't there at the time: a
header inline in Android's form (`CGeneral::GetRandomNumberInRange(int32, int32)` used to subtract), a member a header
couldn't take yet (`CVector::Set`), or another function's draft compiled ahead of it.

**Try:** check whether it has landed since, and try Android's text again. On 2026-11-11 three had: the clouds' position
shifts in `CClouds::VolumetricClouds_Create` (715f40, #1169) and `CPedGroupPlacer::ComputeRandomisedGangSize` (#849)
match calling `CGeneral::GetRandomNumberInRange`, Heli.cpp's `SetVector` is `CVector::Set` (6c4560, 6c45b0, #791),
and `CPlane::DoPlaneGenerationAndRemoval` (#1668) only needed `FindPlaneCreationCoors`, which matches now. Search the
open cleanup issues for "once", "when ... is matched" and header names, and the tags for "yet".
