# A byte count tested before its float copy

Family: floats

**Symptom:** the original tests a signed byte with `test cl, cl` and `jle` around the `fild`/`fstp` that copies it to a
float, where yours compares the float with `fcomp` against `0.0f` (`CTheScripts::ClearSpaceForMissionEntity`, `486b00`, with
`CCollisionData::m_nNoOfLines`).

**Try:** test the member itself, not the float copy: `float nStoreLines = pColData->m_nNoOfLines; if
(pColData->m_nNoOfLines > 0) pColData->m_nNoOfLines = 0;`. The later restore still tests the float (`nStoreLines > 0`), as
the original does. The frame slots, which looked swapped while the test was on the float, came right with it.
