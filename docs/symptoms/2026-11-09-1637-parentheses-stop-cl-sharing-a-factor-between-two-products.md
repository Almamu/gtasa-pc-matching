# Parentheses stop cl sharing a factor between two products

Family: floats

**Symptom:** two products with factors in common, such as `scale * (5.0f / 70.0f) * TimeStep * fStickSens * fStickX` and
`scale * (3.0f / 70.0f) * TimeStep * fStickY * fStickSens`, come out with cl multiplying the shared factors once and
using the result for both (`fld FOV; fmul; fmul; fmul`, then `fmul st(1)` into each), where the original multiplies each
chain out in order: `fld c1; fmul st(1); fmul [TimeStep]; fmul [fStickSens]; fmul [fStickX]`, then `fmul c2; fmul
[TimeStep]; fmul st(1); fmul [fStickSens]`. Seen in the keyboard arm of `CCam::Process_FollowPedWithMouse` (`50f970`).
Declaring the scale as a local, writing `FOV / 80.0f` or reordering the factors all still shared them.

**Try:** parenthesise the leading part of each chain: `(((5.0f / 70.0f) * (FOV * 0.0125f)) * CTimer::GetTimeStep()) *
fStickSens * fStickX` and `(((((FOV * 0.0125f) * (3.0f / 70.0f)) * CTimer::GetTimeStep()) * fStickY) * fStickSens)` gave
the original's code for that arm. As with #1022's `0.5 * PI / 180`, cl's front end keeps the parentheses as a boundary
it doesn't reassociate across. Whether the original had them is unknown (the function is still a draft).
