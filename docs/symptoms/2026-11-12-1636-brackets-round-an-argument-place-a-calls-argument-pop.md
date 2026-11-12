# Brackets round a call's arithmetic argument place its argument pop

Family: floats

**Symptom:** right after a call that returns a float, the original keeps the result's first use ahead of the deferred
`add esp, N` (`fld st(0); fmul [edi]; add esp, 10h`) where cl pops first (`add esp, 10h; fmul [edi]`), and further down
an integer load (a reference parameter's pointer) sits one x87 instruction away from the original's place. Parentheses
round each operand of the statements after the call change nothing.

**Try:** brackets round an arithmetic argument of the call itself. `CCurves::CalcCurvePoint` (43c900) matched with
`CalcCorrectedDist((Time * BendDist_Time), ...)`, which fixed both spots at once. gen.py's `lone` generator found it first
as brackets round the whole call (`x = (f(...));`, a FAKEMATCH form); bracketing the argument's product gives the same
code and is natural, so when `lone` finds a call bracket, try the call's arithmetic arguments before keeping it.
