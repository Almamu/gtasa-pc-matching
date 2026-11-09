# A chain of products is reordered unless its factors are locals

Family: floats

**Symptom:** the original multiplies two groups and then the rest in order (`fld x; fmul x; fmul k1; fld s; fmul k2;
fmulp; fmul [T]; fmulp`), and ours, from `x * x * k1 * (s * k2) * T * sign`, multiplies everything onto whichever operand
is already on the FPU stack, in another order, whatever the parentheses. Seen in `CCam::Process_Rocket`'s pad input
(511b50, #26).

**Try:** give each group a local of its own: `float fSpeedX = fStickX * fStickX * 0.0001f; float fScaleX = fFOVScale *
0.0571428575f; StickBetaOffset = fSpeedX * fScaleX * CTimer::GetTimeStep() * fSignX;` gave the original's instructions
for both offsets. The value the groups share (`fFOVScale`) is then stored and reloaded as in the original.
