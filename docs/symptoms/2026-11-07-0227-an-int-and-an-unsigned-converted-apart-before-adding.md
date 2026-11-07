# An int and an unsigned converted to float apart, before they're added

Family: floats

**Symptom:** `fild` of an `int` global, then `fild` of an unsigned with its `test; jge; fadd __real@4f800000`, then `fadd
st(0), st(1)`, with the `int`'s copy left in `st(1)` for a later compare and popped with `fstp st(0)` on the other paths.
Writing the sum as `int + unsigned` gives one integer `add` and a single `fild` instead.

**Try:** cast the `int` to `float` before the sum, so each side is converted on its own: in `CCredits::PrintCreditText`
(`5a8660`), `(float)RsGlobal.screenHeight + PixelsDown + 20.0f - PixelsScrolled` matched, with `OnScreenY <
(float)RsGlobal.screenHeight - 20.0f` reusing the kept copy, where Android's `RsGlobal.screenHeight + PixelsDown - ...`
added the integers first.
