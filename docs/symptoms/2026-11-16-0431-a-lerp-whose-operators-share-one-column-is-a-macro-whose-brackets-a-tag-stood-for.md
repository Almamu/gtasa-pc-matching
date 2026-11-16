# A lerp whose operators share one column is a macro whose brackets a tag stood for

Family: floats

**Symptom:** a matched function needs a bracket round one argument or right-hand side that changes nothing in C++
(FAKEMATCH, #1766's kind), and libGTASA's rows put every float operation of that expression (the subtraction, the
multiply and the add of a lerp, or a random fraction's modulo, multiplies and add) at one column, the argument's or the
right-hand side's first, where a written-out expression has a row at each operator. A scan of every tagged function's
rows for lines whose two or more `vadd`/`vsub`/`vmul`/`vdiv` sit at one column (`lines.py --cols`, files under `.h`
left out) finds them.

**Try:** the expression as a function-like macro, fully bracketed, with a placeholder name: its own brackets are the
bracket cl 13 needs. Four tags went this way (fm1): `CCam::Process_DW_PlaneCam2` (51cc30, `fwd *= (1.0f - 2.0f *
(t))`, Camera.cpp:18674's multiply by -2 and add of 1 at column 10), `CCam::Process_DW_HeliChaseCam` (51a740, the source
lerp `((a) + ((b) - (a)) * (t))` for all three components, 17760:17 and 17762:6, where only x had been bracketed),
`CCam::Process_DW_BirdyCam` (51b850, the sine-eased lerp for all three, 18247:18 and 18248:7) and
`CVehicle::AddSingleWheelParticles` (6de880, vel.z's `(((rand() % 10000) * 0.0001f) * ((hi) - (lo)) + (lo))`,
Vehicle.cpp:6994:15). A macro adds no symbols, so the count-fragile 51a740 kept matching. The same scan's other hits in
those functions were already written out and matching, and it found nothing for the other bracket tags; the brackets of
`Process_Editor`'s Beta step (50f3f0) aren't a macro's (the rows have the constant ahead of XValues at their own
columns, and only `(DEGTORAD(1.5f) * XValues) / 19.0f` also matches, a bracket still).
