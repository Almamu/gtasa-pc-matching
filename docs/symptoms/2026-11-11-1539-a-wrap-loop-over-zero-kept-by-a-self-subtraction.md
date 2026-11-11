# A wrap loop over a difference that's always zero is kept by subtracting a copy

Family: loops

**Symptom:** the original loads `0.0f` (`fld fZero`) and runs both `while (d > PI) d -= TWOPI; while (d < -PI) d += TWOPI;`
loops on it, then tests `fabs(d) > HALFPI`, where `float d = 0.0f;` lets cl fold the loops and the test away.
`CCamera::StartTransition` (515200).

**Try:** Android's `TargetOrientation = TempBeta; float CamDiff = TempBeta - TargetOrientation;`: cl only folds the
subtraction to 0 after it has laid the loops out, so they stay, as in the original.
