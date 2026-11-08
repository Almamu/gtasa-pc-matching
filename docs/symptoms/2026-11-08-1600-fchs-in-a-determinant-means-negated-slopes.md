# fchs in a determinant means negated slopes

Family: floats

**Symptom:** the original negates two slopes (`fchs` on m1 in place, `fld m2; fchs`) and works out
`(-m1) - (-m2)` and `(-m1) * c2 - (-m2) * c1`, where ours, from Android's `determinant1 = m2 - m1;
determinant3 = c1 * m2 - m1 * c2;`, has no `fchs` and other operand orders.

**Try:** Android's unused `float a, b, c, d;` are the lines' coefficients: `a = -m1; b = -m2; determinant1 = a - b;
determinant2 = c1 - c2; determinant3 = a * c2 - b * c1;`. In `CRunningScript::ProcessCommands1400To1499`'s
GET_2D_LINES_INTERSECT_POINT (48eaa0, #69), with its zero tests against `0.0` (the original's `fcom qword`), not `0.0f`,
and the slope's divisor as `temp_float9 = temp_float1 - temp_float3; if (temp_float1 - temp_float3 == 0.0) temp_float9 =
0.000001f;`, which compares the kept difference with `fcom` as the original does. What's left there (m2 kept on the x87
stack where the original keeps m1) didn't move with statement or declaration order.
