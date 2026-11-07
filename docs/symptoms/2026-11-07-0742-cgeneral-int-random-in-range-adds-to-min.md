# CGeneral's int GetRandomNumberInRange adds to min

Family: game

**Symptom:** a caller with variable bounds loads `max` and `min` before `rand`, then `fimul (max - min)` and `add eax, min`
after `__ftol2`, where `General.h` had `min - (int32)(num * (min - max))` (`sub min, eax`). Seen in
`CPostEffects::HeatHazeFXInit`'s `hpS[i]` (#40).

**Try:** `General.h` now has Android's `min + (int32)(num * (max - min))`, with PC's `* (1.0f / 32768.0f)`. With constant
bounds both forms compile alike (`cl` folds the two negations of `0 - (int)(x * -c)`), which is why every caller accepted
before still matches: `try-func.py --all` was clean with the change.
