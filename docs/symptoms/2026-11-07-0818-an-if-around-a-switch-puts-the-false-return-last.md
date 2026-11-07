# An `if` around a `switch` puts the shared `return false` last

Family: flow

**Symptom:** in `CCover::FindCoordinatesCoverPoint` (`699570`) every failed test jumps to a `return false` at the very end of the
function, and the switch's last test is `jne` to it with the last case falling through. Android's `if (!bPedFound) return false;
switch (...) {...} return false;` puts that block right after the dispatch instead. A `default: return false;` puts it there too,
and writing the cases in another order changes nothing.

**Try:** `if (bPedFound) { switch (...) {...} } return false;`.
