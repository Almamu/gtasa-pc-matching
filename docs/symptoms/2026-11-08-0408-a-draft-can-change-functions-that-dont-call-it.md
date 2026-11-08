# A draft in NONMATCHING can change functions that don't call it

Family: tools

**Symptom:** after wrapping a draft in `#ifdef NONMATCHING`, the full `build.py` stops matching in another function of
the same file that had been accepted, although `try-func.py` still says it matches. In `carctrl.cpp` (#27), putting
`CCarCtrl::SlowCarDownForOtherCar` (42d0e0) under the `#ifdef` moved the `floor` temporary of
`FindMaximumSpeedForThisCarInTraffic` (434400) from `[esp + 0x40]` to `[esp + 0x2c]`: 8 bytes. It calls neither directly
(SlowCarDownForCarsSectorList does). The other way round, `ReconsiderRoute` (42fc40) only matched while its draft
callees `FindNodesThisCarIsNearestTo` and `FindLinksToGoWithTheseNodes` were compiled: with them in the `#ifdef` its
frame was 0x18 bytes against 0x24, and `try-func --draft` (which compiles them) reported a match.

**Try:** leave such drafts compiled, outside the `#ifdef`, with their `nonmatching` row: they're not linked, and their
asm stays. Say why in the draft's comment. Run the full build after every `--draft`, not just `--link-only`, and if a
function only matches under `--draft`, compile its draft callees.
