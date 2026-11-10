# An inline added to a shared header moves another file's code

Family: order

**Symptom:** after adding a declaration to a widely included header, the build stops matching in a function of another
file that doesn't use it, with only operands or registers swapped. Android's `inline CVector operator*(const CVector &,
const CVector &)` added to `Vector.h` (after `operator*(const CVector &, float)`, or at the end of the file) swapped the
loads of `CTimer::GetTimeInMilliseconds() + unk_8c8148` in `CAEPoliceScannerAudioEntity::PlayLoadedDialogue` (4e7156).
Five `CColPoint` setters and getters inserted in the middle of the class (chunk-17's layout) swapped two `mov`s in
`SurfaceInfos_c::LoadAdhesiveLimits` (55d1d3), which includes `ColPoint.h` and uses none of them.

**Try:** run the full `build.py` after any header change, not just `try-func.py` on your own file, and look up which
function the differing bytes belong to. Appending the `CColPoint` members after the last existing one kept
`LoadAdhesiveLimits` matching; the `CVector` operator had to go in `Physical.cpp`, its only user, with a comment (#6, part
2). Same family as calls in a sum following declaration order.
