# A repeated term bracketed at every copy

Family: floats

**Symptom:** a function that writes the same scaled term many times (`x + edgeAmount * (RsGlobal.screenWidth / 640.0f)`
in each of `CFont::RenderString`'s nine recursive calls, 719b40) differs in one copy only: there the original loads
`RsGlobal.screenWidth` before it reloads `y` and pushes, and cl after. Bracketing that copy, or any one copy, or each
argument, product term or comparison side in turn (the parentheses searches), didn't move it.

**Try:** bracket the term whole at every copy at once, `x + (edgeAmount * (RsGlobal.screenWidth / 640.0f))`, as a
`SCREEN_SCALE_X(a)`-style macro (`((a) * (... / 640.0f))`, PostEffects.cpp has one) would expand: RenderString matched,
with or without the `Details.SlopeRefX +=` copies bracketed too. Same family as `*two-lone-calls-bracketed-together*`:
one site at a time is not the same search as all sites at once.
