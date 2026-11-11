# A `while` search loop keeps a later inline a call, where a `for` lets it inline

Family: calls

**Symptom:** a small inline after a search loop is inlined where the original calls its out-of-line copy, and nothing
else differs. `CTaskSimplePlayerOnFoot::PlayIdleAnimations` (6872c0, #264): `CGeneral::GetRandomNumberInRange(0, 4)`
(the original calls 407180) in a `do ... while` after `for (pAnim = First(); pAnim; pAnim = Next(pAnim)) { if (...) {
bFoundAnim = true; break; } }`. The logging compiler scored it `weighted=45` against `inlT=74`. Early returns in place of
the flag (40), more `&&` terms (53) and other forms of the do-while kept it inlined.

**Try:** the search loop as a `while`: `pAnim = First(); while (pAnim) { if (...) { bFoundAnim = true; break; } pAnim =
Next(pAnim); }` scored 89 and matched, with the loop's own code unchanged. As `while (pAnim && !bFoundAnim)` it stays
inlined (47). So 2026-11-11-0425's `while` does work here: on the loop ahead of the call, not on the do-while round it.
