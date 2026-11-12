# A float comparison through two const locals

Family: floats

**Symptom:** the original compares two computed floats with `fxch st(1); fxch st(1); fcompp; fnstsw ax; test ah, 41h;
jne`, where a draft that first stores them in two `const float` locals (as Android writes it) gives `fxch st(1); fcompp;
test ah, 5; jp`, and its x87 code computes the first value's `fabs` before the branch of the second operand's inlined
`GetPosition()` instead of after it. The function's registers also differ (a vehicle-pointer local Android has kept the
entity in a callee-saved register across a call where the original reads it again).

**Try:** write both values straight into the `if` (`if (CMaths::Abs(DotProduct(n[1], pos) + d[1]) <
CMaths::Abs(DotProduct(n[3], pos) + d[3]))`) and pass the entity pointer itself to the call that takes a `CEntity &`
instead of the cast local. That matched `CTaskComplexDiveFromAttachedEntityAndGetUp::CreateFirstSubTask` (657820),
68 normalised instructions off before; with the locals dropped, one valued local (Android's `pVehicle`, now used only for
the move speed) was still needed for the dot product's x term.
