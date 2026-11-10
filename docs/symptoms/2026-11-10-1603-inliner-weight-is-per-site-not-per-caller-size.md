# The inliner's weighted score doesn't grow with the rest of the caller

Family: calls

**Symptom:** `CPed::KillPedWithCar` (`5f0360`, #237), written from Android's, inlines `CVector::MagnitudeSqr`, a
`CVector * float`, the `float * CVector` of `vecDelta -= ...` and both `CMaths::Min` calls, where the original calls
them, but it also inlines what the original inlines (the first `operator-`, the `CVector * float` products of
`ApplyForce`'s arguments). The logging compiler gives those sites weighted scores of 35, 72, 29, 34 and 29 against
`inlT=74`, and 21 and 24 for the ones both inline, so `/d2inlT26` reproduces the original's choices.

**Tried:** cutting the function down to its first arm (deleting the second `else if` and everything in it) left
`MagnitudeSqr`'s weighted score at 35 and the first `operator-`'s at 21, so the weight isn't scaled by the size of the
caller around the site. It does climb steeply with nesting (the knocked-up arm's operators score 1518 to 6030). So
when one function's call sites are all inlined a step further than the original's, look for the source shape at each
site (how deeply it's nested, how many branches lead to it), not for a missing statement elsewhere. **Unconfirmed**
what does give the original's higher weights here.
