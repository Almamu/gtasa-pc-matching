# A float scaled in an if stays on the x87 stack after it

Family: floats

**Symptom:** after a two-way scale (`fmul [0.6]` in one arm, `fmul [1.2]` in the other), ours reloads the other operand and adds `st(1)` (`fld [z]; fadd st(1)`), then drops the scaled value later with `fstp st(0)`. The original adds into it directly (`fadd [z]; fadd [2.0]`). A `?:` of the two constants is worse still: ours loads the constant in each arm and multiplies after the join. Seen in `CRadar::Draw3dMarkers` (585bf0), car case: Android's `fVehicleTop *= model == 553 ? 0.6f : 1.2f; vecPos.z += fVehicleTop + fArrowSize;`.

**Try:** put the whole product in the conditional and use it in the sum: `vecPos.z += (cond ? fVehicleTop * 0.6f : fVehicleTop * 1.2f) + fArrowSize;` matched. Writing the `if`/`else` and the sum in any order didn't.

The object/pickup case is the same family. The original has `fld [z]; fadd [top]; fadd [1.8]` in one arm and `fadd [1.6]` in the other, where Android adds 1.0 or 0.8 to `fVehicleTop` and then adds `fArrowSize` (0.8). Writing the whole sum in each arm, `vecPos.z += fVehicleTop + 1.0f + fArrowSize;`, matched: cl folded `1.0f + fArrowSize` into 1.8 itself.
