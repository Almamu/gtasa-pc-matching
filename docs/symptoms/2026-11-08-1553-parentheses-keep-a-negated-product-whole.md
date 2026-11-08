# Parentheses keep a negated product whole

Family: floats

**Symptom:** the original works out `-(Width * cos)` and `-(Width * sin)` once each (`fld; fchs`, one kept on the x87
stack and one in a stack slot) and adds them where they're used, with a frame 4 bytes bigger than ours. Android's
`x1 = -Width * cos_float + Height * sin_float;` (and the same for `y1`, `x3`, `y3`) gives cl subtractions with an `fchs`
at each use instead, and no slot. `-(Width * cos_float)`, `-cos_float * Width`, locals for the products and `-1.0f *`
didn't change it.

**Try:** parenthesise the whole term, `x1 = (-Width * cos_float) + Height * sin_float;`. That matched
`CTheScripts::DrawScriptSpritesAndRectangles` (464980, #57).
