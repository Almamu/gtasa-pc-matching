# Parentheses in a shared inline's return act on every call site

Family: floats

**Symptom:** a draft comes closer, or matches, with brackets round the return expression of a widely used inline
(`DotProduct`, `CVector::MagnitudeSqr`, `CMaths::Sqr`), but the same header change moves matched functions elsewhere.

**What it is:** `return (a + b);` in the inline does the same as wrapping each call, `x = (DotProduct(u, v));`. Matched
functions that already wrap their call (`CPhysical::ApplySpringDampening`'s `(DotProduct(...))`, #1713) don't move when the
header gains the brackets; those that call it bare do. So a header form is only right if every inlined use wants it.
A sweep of ~100 header variants over all 810 drafts and every matched function (helpers in
`/home/owner/.cache/gtasa-pc/helpers/nhdr/`) found:

- `DotProduct` bracketed: 13 drafts closer, `CGlass::BreakGlassPhysically` (71cf50) matching, but 8 matched functions
  change (RayPolyPOP, ProcessSuspension, CAutomobile::ProcessControl, ProcessBikeWheel, IsPointBehindOccluder...). Any
  bracketing of single terms is worse. `CVector::MagnitudeSqr` bracketed: 15 drafts closer, 37 matched functions change
  (all of TaskGoTo.cpp's: its inline weights move). `CMaths::Sqr`, `DecompressNormalFloat`, `CGeneral`'s random ranges:
  mixed or break matched functions.
- Kept (no matched function moves, only drafts rise): `CVector2D`'s `DotProduct`, `DecompressTranslationFloat8`,
  the seconds in `CClock::GetMinutesSinceMidnight`, `CVector::operator/=`'s `oof`, and the product inside
  `FX_RAND_SIGNED`. `CTrainNode::GetLengthFromStart` bracketed helped `CTrain::ProcessControl`'s draft until #1813
  bracketed the node's GetCoorsX/Y/Z; on top of those it takes the draft back a little, so it stays bare.
- No effect on any draft: the setters/encoders (`x * 8.0f` into a short), audio zones, occlusion, pickups, water flow,
  TimeCycle, Timer, quaternion and font getters.

**Try:** for a draft that wants a bracketed `DotProduct`/`MagnitudeSqr`, wrap its own calls instead (a FAKEMATCH, #1692);
BreakGlassPhysically matched with the first two of its three dot products wrapped (#1829), where no single wrap did.
