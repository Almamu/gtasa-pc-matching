# FAKEMATCH cleanups, first batch

## Done

- sa_modern#662: the four update loops of `FrameUpdateCallBackNonSkinned`, `...CompressedNonSkinned` and
  `...WithVelocityExtractionNonSkinned` are plain `while (*pp) { ...; pp++; }` loops, which keep `CQuaternion::Normalise`
  out of line as the `if` + `do` form did (the `while` symptom of sa_modern#335).
- sa_modern#391: `CDraw::CalculateAspectRatio`'s flags are named, `FrontEndMenuManager.m_PrefsUseWideScreen` (ba6793) and
  `TheCamera.m_WideScreenOn` (b6f065). The identical arms stay: the unused load only comes from them, as in
  `CCamera::AvoidTheGeometry`, which isn't marked.
- sa_modern#740, sa_modern#755 (GetLookAtOffset): stores in reverse order are chained assignments.
- sa_modern#755 (MoveBonesToTarget), sa_modern#834, and the last test of sa_modern#713: negated float tests before an exit are positive tests with
  the rest nested inside, in a new symptom file.
- sa_modern#833, sa_modern#848: a bool result through `if (...) return true; return false;`, as decompiling.md already says.

## Left

- sa_modern#658 matches as `0.5f * (Details.ScaleY * 32.0f) + Details.ScaleY * 2.0f`, but that change to font.h flips
  `CStats::FindCriminalRatingString` (Stats.cpp's pad, sa_modern#1259), so it goes in a pull request of its own.
- sa_modern#492, sa_modern#578, sa_modern#713's bHit, sa_modern#778, sa_modern#788: tried and commented on, still open.
