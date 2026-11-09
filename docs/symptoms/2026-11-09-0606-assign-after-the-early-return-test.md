# Assign a float after the test that returns early

Family: order

**Symptom:** a float local set to a constant, then changed in one arm that also has an early `return false`: the original
pops the first value (`fstp st(0)`) as it enters the arm and loads the second (`fld`) only once the test has passed, and
lays the other arm and the `return false` out after the final return; ours loads the second value before the test and
pops it on the way out. `CAutomobile::GetTowBarPos` (`6af250`), the tractor's `fOffsetY = TRACTOR_OFFSET_Y` before its
trailer test.

**Try:** put the assignment after the test (`if (trailer && model != 610) return false; fOffsetY = TRACTOR_OFFSET_Y;`).
With that, `if (towtruck || tractor) {...} else {...} return false;` matched, while Android's `switch` with the two cases
and a `default` didn't, either way round.
