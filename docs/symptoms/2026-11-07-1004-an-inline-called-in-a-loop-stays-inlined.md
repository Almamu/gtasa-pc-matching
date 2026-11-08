# GetRandomNumberInRange in a do-while is inlined, where the original calls it

Family: calls

**Symptom:** `CTaskSimplePlayerOnFoot::PlayIdleAnimations` (6872c0) calls the out-of-line `random` (407180) inside
`do { anim = CGeneral::GetRandomNumberInRange(0, 4); } while (lastIdlePlayed == anim);`, three `if`s deep. cl inlines it:
the logging compiler gives `early=47 weighted=49` against `inlT=74`. The weight stayed 49 with the loop written as a
`while` with the call in its condition, as a `goto`, and with the enclosing condition split into two nested `if`s, and
switching `General.h`'s body to Android's `min + (int32)(num * (max - min))` (the form of the copy at 407180) didn't stop it
either. With the call made through a non-inline declaration, the rest of the function matched.

**Try:** nothing natural found; it's a draft. `ProcessEffects` (68aa70) in the same file calls `random` out of line too, so
whatever keeps it out of line holds for the whole file.
