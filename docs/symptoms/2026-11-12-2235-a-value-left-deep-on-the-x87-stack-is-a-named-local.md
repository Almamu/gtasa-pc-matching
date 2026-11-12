# A value left deep on the x87 stack and popped after the compare is a named local

Family: floats

**Symptom:** the original multiplies a constant into a value that sits under another one on the x87 stack, leaving it
there (`fld [c]; fmul st(2)`, then `fcompp` and a separate `fstp st(0)`), where cl brings the value to the top and
consumes it (`fxch st(1); fmul [c]; fcompp`). In `CVehicle::UpdateTrailerLink` (6dfc50) the value was the time step's
`CMaths::Max`, under the `fsqrt` of the length, in `vecDelta.Magnitude() > TOW_TRAILER_MAX_POS_DIFF * Max(...)`.

**Try:** give the kept value a named float local that dies at the compare; cl then keeps it on the x87 stack and pops
it after the test. In 6dfc50 the squared length and the Max both went into locals ahead of the test
(`float fDistSq = vecDelta.MagnitudeSqr(); float fTimeStep = CMaths::Max(...);
if (CMaths::Sqrt(fDistSq) > TOW_TRAILER_MAX_POS_DIFF * fTimeStep || ...)`); the Max alone in a local loads the squared
length after it (21 instructions off), and the magnitude in a local is 14 off.
