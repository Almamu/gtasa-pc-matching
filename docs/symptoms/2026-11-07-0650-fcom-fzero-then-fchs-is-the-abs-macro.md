# `fcom 0.0; jp; fchs` is the `ABS` macro

Family: floats

**Symptom:** `fcom dword ptr [fZero]; fnstsw ax; test ah, 5; jp skip; fchs; skip:`, where yours has `fabs`. In
`CHeli::SendDownSwat`, Android has `CMaths::Abs(TargetPedCoors.z - TempZ)`.

**Try:** `ABS(TargetPedCoors.z - TempZ)` from Maths.h. The compiler merges the macro's copies of the expression, so it's
evaluated once.
