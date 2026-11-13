# A float local vs its macro written out at each use

Family: floats

**Symptom:** an x87 sum `0.5f * width + HUD_X(40.0f)` where the original loads the constant first (`fld [0.5]; fmul
st(1)`) and evaluates the left term first, but cl copies the local (`fld st(1); fmul [0.5]`) and computes the
right-hand `HUD_X(40.0f)` first. Operand orders, `/ 2.0f` and brackets on the local didn't move it.

**Try:** drop the local and write the macro out at each use, with brackets round the first product:
`float centreX = (0.5f * HUD_X(94.0f)) + HUD_X(40.0f);` (cl still shares `HUD_X(94.0f)`). Written out without the
brackets, or the brackets with the local, stayed 50 bytes off; together they matched
`CRadar::TransformRadarPointToScreenSpace` (583480). Another pair of changes that are each neutral alone (#2001).
