# A constant times a scaled screen size stays two multiplications

Family: floats

**Symptom:** `fild screenWidth`, `fmul 1/640`, `fld 50.0`, `fmul st, st(1)`, with the scaled value kept for the next use, as in
`CLoadingScreen::RenderLoadingBar`. `screenWidth / 640.0f * 50.0f` and `screenWidth * (1.0f / 640.0f) * 50.0f` fold both constants
into one, and named locals for the scale move the work into the `if` that uses the result.

**Try:** put the constant first, with the scale in brackets: `50.0f * (RsGlobal.screenWidth * (1.0f / 640.0f))`, written out for
each value, as `cl` shares the repeated scale by itself. All four of that function's coordinates matched that way.
