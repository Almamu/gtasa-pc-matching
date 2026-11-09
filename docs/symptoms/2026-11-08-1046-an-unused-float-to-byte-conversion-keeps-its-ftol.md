# An unused float-to-byte conversion keeps its __ftol2

Family: floats

**Symptom:** the original calls a few getters and throws their results away (`call ...; fstp st(0)`), and yours has those
calls followed by the arithmetic, `__ftol2` calls and the loads of other globals. Seen in `CAutomobile::ProcessBuoyancy`
(`6a8c00`, #273): Android works out a splash colour, `uint8 Red = (CTimeCycle::GetAmbientRed_Obj() + ...) * ...`, and a
`CRGBA` from it, which nothing uses.

**Try:** cl drops unused float arithmetic, but not the calls in it, and a conversion to an integer is a call to
`__ftol2`. With the colours as `float`s and no `CRGBA` built from them, only the getters' calls and the `rand` were left, as in
the original.
