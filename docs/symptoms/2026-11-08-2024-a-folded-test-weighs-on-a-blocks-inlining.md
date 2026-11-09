# A test the optimiser folds still weighs on a block's inlining

Family: calls

**Symptom:** inside one block of a big function the original calls the out-of-line copies of small inline helpers
(`CVector__Add`, `_scaleVector` for `operator/`, `CVector__MagnitudeSqr`) where yours inlines them, and the rest of the
function is the same. Seen in `CBike::ProcessControl` (`6b9250`, #274): the static-frames block under
`if (!GetIsStuck() && (GetStatus() == STATUS_ABANDONED || GetStatus() == STATUS_WRECKED) && !bGettingPickedUp)`.
The logging compiler shows the helpers' `weighted` scores in that block at 66 to 82 (`operator+` 66, under `inlT`'s 74,
so inlined), and every other test in the condition multiplies them by about 1.8.

**Try:** one more term in the condition. `!bSkipPhysics &&` (always true there, as it was just set to false) puts them
at 118 to 234, out of line as in the original, and costs no code. The function's diff went from 10.7K bytes to 3.2K.
The logging compiler (`run-tool --repo <wt> logging-cl.py ... /d2Fg<log>`) is the quick way to see which conditions
move a block's weights.
