# VC6 sets a register for a float comparison's flag that's tested later

Family: flow

**Symptom:** the original compares two floats, does something else, then branches on the comparison straight from the
FPU flags (`fnstsw ax; test ah, ...; ...; je`), where VC6 builds 0 or 1 in eax (`jne; mov eax, 1; jmp; xor eax, eax`)
and tests that. Seen as Android's `bNearlyZeroTheta = (fCosTheta >= 1 - 0.001); fBeta = 1 - fAlpha;
if (!bNearlyZeroTheta)` in `RpHAnimKeyFrameInterpolate` (7c5ca0) and `RpHAnimKeyFrameBlend` (7c60c0), 621 and 631 bytes.

**Try:** drop the flag and write the comparison in the `if`, keeping the statement between them where it was:
`fBeta = 1 - fAlpha; if (!(fCosTheta >= 1 - 0.001))`. `if (fCosTheta < 1 - 0.001)` is worse (VC6 reverses the
comparison). That matched 7c60c0 outright; 7c5ca0 also needed its dot product's last product bracketed,
`(RwV3dDotProduct(&a, &b) + (a.real * b.real))`, for the x term's operands to load in the original's order.
