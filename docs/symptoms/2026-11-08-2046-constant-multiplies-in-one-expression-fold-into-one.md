# Constant multiplies in one expression fold into one

Family: floats

**Symptom:** the original multiplies by two constants in a row (`fmul [0.5]; fadd st(0), st(0)` for a half doubled
again, or `fmul [1/70]; fmul [9.7]`), where ours has one multiply by the product, or none at all: `(max.y - min.y) *
0.5f * 2.0f` in `CCam::Process_DW_PlaneCam3` (51d100, #26) came out with neither, and `10.0f - newFOV / 70.0f * 9.7f`
in `CCam::Process_DW_PlaneSpotterCam` (51c250) with one `fmul [0.1386]` (`__real@3e0de5ab`, which isn't in the binary).
`cl` folds a chain of constant factors in one expression, divisions by constants included.

**Try:** put the first product in a variable of its own. Android's `CVector d = max - min; d *= 0.5f; fwd1 = d.y *
2.0f;` gave PlaneCam3 both instructions and the match, and `float nearClip = newFOV / 70.0f;` then `10.0f - nearClip *
9.7f` gave PlaneSpotterCam its two multiplies.
