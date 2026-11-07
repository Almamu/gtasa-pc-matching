# A squared length through RwV3dDotProduct on a local goes y, x, z

Family: floats

**Symptom:** on the x87 stack `fld st(0); fmul st(1); fld st(2); fmul st(3)`, z first, where `RwV3dSub` and
`RwV3dDotProduct(&result, &result)` give `fld st(1); fmul st(2); fld st(3); fmul st(4)`, y first.
Seen in both `CVisibilityPlugins::GetDistanceSquaredFromCamera` (`732c80`, `732cc0`, #324) and everything that inlines them.

**Try:** `float dx`, `dy`, `dz` and `dx * dx + dy * dy + dz * dz`. `CVector::MagnitudeSqr` on the `RwV3d` local matches too, and
so does any order of the three squares with plain members of it. Only the macro doesn't.
