# A constant argument makes a call inline that the original keeps

Family: calls

**Symptom:** a small function whose body tests its argument against constants is inlined at a call site that passes a
constant, where the original calls it there (and inlines it at other sites). `CCheat::AllCarsAreShitCheat` (`4394b0`, #32)
calls `ClearVehiclePopulationCheats(ALLCARSARESHIT_CHEAT)` in the original, as `push 2Eh` / `call 439a10`. The logging
compiler scores that call `cost78=107 early=-85`: the constant folds the callee's five `exception != X` tests, so `early`
drops far under `inlS + 5` and it's inlined whatever the call site.

**Try:** pass the constant through a local, `eCheat thisCheat = ALLCARSARESHIT_CHEAT; ClearVehiclePopulationCheats(thisCheat);`.
The early estimate doesn't see through the local (`early=104 weighted=118`, against `inlT=74`), so it stays a call, and
the constant is propagated afterwards, so the call still pushes `2Eh`: AllCarsAreShitCheat and AllCarsAreGreatCheat
matched byte for byte. It's a FAKEMATCH (#1517) until a natural form turns up. Defining the callee out of line in the .cpp,
after the callers, didn't stop it inlining there.
