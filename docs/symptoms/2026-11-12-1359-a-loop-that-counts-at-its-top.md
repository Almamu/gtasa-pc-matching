# A loop that counts at its top

Family: loops

**Symptom:** a `while (!bFlag && n <= max)` loop where the original has no flag register (each failed test leaves the
function), compares the counter against `max + 1` with `jge` at the top and increments it right after, and the
registers of the whole function are rotated (the flag took a byte register the original gives elsewhere).

**Try:** increment at the top of the body and fold the +1 into the bound: `const int max = (int)(...) + 1;
while (!bFlag && n < max) { n++; ... }`. Matched `CPedGeometryAnalyser::ComputeClearTarget` (5f5d80), which had been
off by 37 instructions through the whole function; `n < max + 1` in the test instead was 7 off.
