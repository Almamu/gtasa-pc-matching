# The float on the left of a comparison is loaded first

Family: floats

**Symptom:** `fRadiusSum * fRadiusSum * 1.5 > f2ToTarget` computes the product, then loads `f2ToTarget` and tests `ah, 5`, where the
original loads `f2ToTarget` first, then the product, and tests `ah, 0x41`. Seen in Android's
`CTaskComplexDriveToPoint::IsTargetBlocked(CPed *, CEntity **, int)` (`6432a0`).

**Try:** write the comparison the other way round, `f2ToTarget < fRadiusSum * fRadiusSum * 1.5`. It matched.
