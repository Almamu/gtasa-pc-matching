# A .data tweak read once into a local sets a dot product's term order

Family: floats

**Symptom:** a draft's dot product sums its terms in another order than the original's (x, z, y against z, y, x),
whatever order or brackets the terms are written in, and try-func also reports `data at 0 of .rdata goes to <addr>, in
a section that's the other kind`: the original multiplies by a value in `.data` where the source (Android's) has a
literal, and computes that product once ahead of two arms that both use it.

**Try:** a function-local `static float unk_<addr> = <value>;` for the `.data` value, and the product taken into a
local ahead of the arms (`float TimeS = CTimer::GetTimeStep() * unk_8cccb4;`, then `MIN(x + TimeS, 1.0f)` and
`MAX(x - TimeS, 0.0f)`). The static alone changed nothing; with the local `CCam::Process_Cam_TwoPlayer_Separate_Cars`
(513510) matched and no longer needed brackets round its DotProduct calls. The new local is a valued local, so this is
the count effect (2026-11-09 locals count) in a natural form: look for a value the original computes once and the
source repeats in each arm.
