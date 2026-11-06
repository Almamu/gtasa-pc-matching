# A float test that skips with test ah, 5 / jnp

Family: floats

**Symptom:** a block is skipped by `fcomp; fnstsw ax; test ah, 5; jnp past`, where the source's `if (a <= b) { ... }` gives
`test ah, 1; jne past`. Everything else in the function is the same, and only those two instructions differ. Here `a` is
converted and saved before the call that gives `b`, so what's compared is `b` against the saved `a`.

**Try:** turn the test round into an early way out, as in `CRestart::FindClosestHospitalRestartPoint` and
`FindClosestPoliceRestartPoint`: `if (WhenToUse[loop] > CStats::GetStatValue(181)) continue;` matched where Android's
`if (WhenToUse[loop] <= CStats::GetStatValue(181)) { ... }` did not. The two differ only for a NaN.
