# A helper's own copy can match in a form its inlined copies don't

Family: calls

**Symptom:** a small helper (`CRadar::TransformRealWorldPointToRadarSpace`, 583530) is accepted, but where it's inlined
the original stores the two differences first and multiplies them by one reciprocal kept on the x87 stack (`fld 1.0; fdiv
m_radarRange; fld st(0)`), where cl keeps the differences on the stack and spills the reciprocal. The out-of-line copy is
the same either way, so nothing showed it. `DrawRadarSection` (586110) and `DrawAreaOnRadar` (5853d0, #184) were off by
it.

**Try:** Android's form of the helper: `temp /= m_radarRange;` (CVector2D's `operator/=`, `oof = 1.0f / f`) instead of a
divide per component. The helper still matched and both callers moved; the callers' last differences then came from the
helpers inlined next to it (brackets round `worldPt.x - (tileX * 500 - 3000.0f)` in `TransformRealWorldToTexCoordSpace`,
also still matching on its own). When a caller differs only inside an inlined helper, try the helper's forms against the
caller and keep its own copy as a check.
