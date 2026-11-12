# VC6: statement order inside a case decides whether VC6 cross-jumps it into another case's identical tail

Family: flow

**Symptom:** two switch cases end in the same stores (`_rwD3D9PixelToRGB`, 7ff070: 1555 and 555 both store red,
green and blue from `pixel`), and VC6 sends one case's then-branch into the other case's copy (`js` into 555's code)
where the original keeps both copies, 217 bytes off.

**Try:** order the statements of one case differently even where VC6's scheduler puts the stores back in the same
order: 555's `rgb->alpha = 0xff;` written last (as 888's) instead of first matched it. VC6 merges by source
statements, not by the final instructions. The same idea applied to ifs: `type |= f(...)` instead of
`f(...) | type` in a return expression, and the format calls written into the arguments, matched
`_rwD3D9ImageFindRasterFormat` (7fff00).
