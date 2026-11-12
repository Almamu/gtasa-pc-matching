# An arm laid out inside a later loop is a threaded second test of the same flag

Family: flow

**Symptom:** the original's `else` arm (here `xor edi, edi`) isn't in line: the `if` arm falls straight into the join,
and the `else` arm sits further down, after some later unconditional `jmp` (in `HandlePadButtonDown` 7448b0, after the
loop body's first call), and jumps back up to the join. cl lays out `if (flag) { a = 1; b = true; } else a = 0;` in line
whatever the arms, test sense, `?:`, `switch` or `goto` form.

**Try:** test the same flag twice, once per assignment: `if (CPad::m_bMapPadOneToPadTwo) PadID = 1; else PadID = 0;`
then `if (CPad::m_bMapPadOneToPadTwo) UsingDebugPad = true;`. cl threads the second test from each arm of the first, and
the threaded block ends up out of line. `HandlePadButtonDown` and `HandlePadButtonUp` (744930) matched this way. The same
threading kept an arm in place in `CStreaming::LoadCdDirectory` (5b6170): an unknown extension's arm that clears a flag
(`isValid = false;`, tested later with `if (isValid && !GetCdPosnAndSize(...)) ... else prevModel = -1;`) stays where the
source has it with a near jmp, where a `prevModel = -1; continue;` there, or a `goto`, is tail-merged and moved to the end
of the loop. Android declares `isValid` there and never uses it, which was the hint.
