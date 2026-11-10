# One || anywhere puts the shared false block last

Family: flow

**Symptom:** the original lays out a `bool` function's shared `return false` block at the very end, after the `mov al, 1` return, with long `je`s to it. Ours, from separate `if (...) return false;` tests, puts it in line straight after the last of them. Seen in `CEventGunAimedAt::AffectsPed` (`4b4ee0`, #36). Nesting the vehicle test, or writing it as `if`/`return true`, didn't move it.

**Try:** join any two adjacent early tests with `||`. In `4b4ee0`, joining any pair of the IsPlayer, aggressor, seeing-range, alive and same-group tests matched (I used `!m_pAggressorPed || !IsInSeeingRange(...)`). Joining a test that already has `&&` didn't. This is the other side of [an || in the early returns puts the false block last](2026-11-10-0620-an-or-in-the-early-returns-puts-the-false-block-last.md): an `||` pushes the block to the end, separate ifs keep it in line, so look at where the original has it before choosing.

The `return false` of a float test before an FPU-heavy tail goes in line too, popping the stack first (`jp` over `fstp st(0)`). `CEventGunShotWhizzedBy::AffectsPed` (`4b5120`) has it at the end with `jne`. Putting the rest under `if (fDot > 0.0f) { ...; return ...; } return false;` matched.
