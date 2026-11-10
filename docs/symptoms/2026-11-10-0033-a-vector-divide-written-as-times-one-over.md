# A vector divided by a clamp, written as times one over

Family: floats

**Symptom:** the original works out `1 / max(0.1, r)` and multiplies each component by it, then keeps the next factor on the FPU stack (`fst [esp + 44h]`, `fmulp st(1)`), where cl stores it and multiplies from memory (`fstp [esp + 44h]`, `fmul [esp + 44h]`). Seen in the lock-on push of `CTaskSimpleJetPack::ProcessControlInput` (`67e7b0`, #261), where Android has `vecDelta /= CMaths::Max(0.1f, fRange2D); vecDelta *= 3.0f * (1.0f - fRange2D / fRangeLimit);`.

**Try:** `vecDelta *= 1.0f / CMaths::Max(0.1f, fRange2D);`. Writing it as `vecDelta = vecDelta / ...`, `vecDelta = vecDelta * (...)`, a product in one statement or the factor first all left the difference.
