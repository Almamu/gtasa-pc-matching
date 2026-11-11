# operator- where Android has FromSubtract can set the order an inlined MagnitudeSqr sums its squares

Family: floats

**Symptom:** the reverse of docs/symptoms/2026-11-11-1707-fromsubtract-also-sets-the-order-magnitudesqr-sums-the-squares.md.
Android takes the difference with `vDiff.FromSubtract(a, b)`, sets `vDiff.z = 0.0f` and calls `vDiff.MagnitudeSqr()`, and
the inlined squares come out y first (`fld [vDiff.y]; fmul [vDiff.y]; fld [vDiff.x]; fmul [vDiff.x]; faddp`) where the
original loads x first, 4 bytes off. Seen in `CTaskComplexUseEffect::MakeAbortable` (6322f0, #1008), whose first test had
the sum written out as `vDiff.y * vDiff.y + vDiff.x * vDiff.x` to match. A reference to the ped's position first changed
nothing, and `FromSubtract` with its operands the other way round was 15 bytes off.

**Try:** `CVector vDiff = a - b;`, keeping Android's `vDiff.z = 0.0f;` and `vDiff.MagnitudeSqr()`. It matched, with the
function's second difference left as Android's `vDiff.FromSubtract(...)` (the original calls the out-of-line FromSubtract
and MagnitudeSqr there). So when a written-out sum of squares is tagged, try whichever of `operator-` and `FromSubtract`
the code doesn't have yet.
