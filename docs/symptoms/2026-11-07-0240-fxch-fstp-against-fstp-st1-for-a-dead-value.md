# `fxch st(1) / fstp st(0)` against `fstp st(1)` for a dead value

Family: floats

**Symptom:** under a fresh result on top of the FP stack, the original drops a dead value with `fxch st(1) / fstp st(0)`, and
yours with `fstp st(1)`: two bytes, which shift the rest of the function. In `CBirds::Render` (`712810`, #301) the dead value
is `Range * 0.7f`, shared by `if (Dist > Range * 0.7f)` and `1.0f - (Dist - Range * 0.7f) / (Range * 0.3f)`, and it's dropped
right after the `fsubr`.

**Try:** unsolved. None of these changed it: `MAX` for `CMaths::Max`, `255.0f` on the left, `0.3f` on the left, a local for
the fade with an `if` for the clamp, a local for `Range * 0.7f`, an `else` for 255, an `Int32` result, `Diff.Magnitude()`
twice, the distance without its `Diff`. The function is a draft.
