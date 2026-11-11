# A float getter inlined into a product is multiplied last

Family: floats

**Symptom:** `x * k` from an inline getter (`return SpeedX / 16383.5f;`) multiplied by another float, where the original
multiplies by the constant first (`fmul [k]`, then `fmul [Interp]`) and ours by the other float first.
`CVehicleRecording::InterpolateInfoForCar` (459b30) had it for its three speeds, with `pCarState->GetSpeedX() * Interp`.

**Try:** the getter's expression written out in place, `(pCarState->SpeedX / 16383.5f) * Interp`. `Interp * GetSpeedX()`
and a getter that multiplies by `1.0f / 16383.5f` both still gave Interp first. It's a FAKEMATCH (#1510) while the
getter's own form isn't known.

**Later:** the getter with its return in parentheses matches with Android's call, which closed #1510: docs/symptoms/2026-11-11-1435-a-getter-whose-return-is-in-parentheses-isnt-reassociated.md.
