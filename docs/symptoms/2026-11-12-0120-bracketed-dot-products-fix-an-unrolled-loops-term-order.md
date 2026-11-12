# Bracketed dot products fix an unrolled loop's term order

Family: floats

**Symptom:** in a loop cl unrolls (a fixed count of 12, six copies), the dot products' three products come out in
another order in some or all of the copies (x or y first where the original loads z first), and no order of the terms,
of DotProduct's arguments, or of the subtractions after it moves them. A dot product outside a loop can show the same
as a spare `fld st(2)` the original keeps where cl has `fxch st(2)`, or as terms summed x, z, y where cl gives z, y, x.

**Try:** parentheses round every DotProduct (and Magnitude) call in the function at once, as a bracketed `return` in
Vector.h would give: `float pdtp = (DotProduct(pSphere->m_vecCentre, pCam->Front)) - planeD;` with
`float planeD = (DotProduct(pCam->Front, pCam->Source));`. That matched both copies of the sphere loop
(`GetNearestDistanceOfPedSphereToCameraNearClip` 50d590, from 20 bytes off; `CCamera::ImproveNearClip` 516b20, from 46,
which also needed its three `Magnitude()` calls bracketed), `CCamera::AvoidTheGeometry` (514030),
`CCamera::CalculateMirroredMatrix` (50b380, with the first statement's whole right-hand side bracketed too) and
`CCamera::Find3rdPersonCamTargetVector` (514970). The dot product written out with each product in parentheses got 50d590
to 4 bytes but no further. The header form breaks other matched functions (#1830), so these are FAKEMATCH #1855. In
`Process_Cam_TwoPlayer_Separate_Cars` (513510) the bracketed `Magnitude()` fixed two places (38 to 6 bytes); its last
dot product's term order then needs CPlaceable::GetPosition's if/return form (#1275) at five or more of the function's
ten calls, though not at just any five, so it isn't only a count.
