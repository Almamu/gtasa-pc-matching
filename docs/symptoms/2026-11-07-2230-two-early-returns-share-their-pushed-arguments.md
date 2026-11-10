# Two early returns with the same body push their arguments before the test

Family: flow

**Symptom:** the original pushes `pPed` and loads `ecx` with `this` before a float compare, and both outcomes call a
function with those arguments (one `HasCircledTarget`, the other `QuitIK`), with the finishing block laid out first.
`CTaskSimpleGoToPointFine::ProcessPed` (663540, #259) has `if (dist <= r * r || HasCircledTarget(pPed)) { QuitIK(pPed);
Finish(pPed); return true; }` in Android, which puts the moving code first and pushes after the test.

**Try:** two ifs with the same body, `if (dist <= r * r) { QuitIK; Finish; return true; } if (HasCircledTarget(pPed))
{ QuitIK; Finish; return true; }`: `cl` merges the tails and hoists the shared arguments. Inverting the `||` into
`if (dist > r * r && !HasCircledTarget(pPed)) { ... return false; }` didn't help. In `CTaskComplexGangLeader::ShouldLoadGangAnims`
(65e7f0) the opposite held: one `if (... || CStreaming::IsVeryBusy()) return false; return true;` keeps branches where
separate ifs give `neg`/`sbb`/`inc`.
