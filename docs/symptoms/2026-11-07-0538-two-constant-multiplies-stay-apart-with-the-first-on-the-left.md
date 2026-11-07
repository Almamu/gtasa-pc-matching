# Two constant multiplies stay apart with the first on the left

Family: floats

**Symptom:** the original has `fld [x]`, `fmul [0.02]`, `fmul [-1000.0]`, and `x * 0.02f * -1000.0f` compiles to one `fmul` by -20.0, which
isn't in the original's pool of constants. `CPlane::ProcessControl` (`6c9260`), for its fire timer.

**Try:** `-1000.0f * (x * 0.02f)` matched, as did a local holding `x * 0.02f`. `x * (0.02f * -1000.0f)`, `(x * 0.02f) * -1000.0f` and a
`-=` of the positive form didn't. Timing several forms is cheap: a function has one of these and the rest match.
