# An inline's result in a local keeps it out of line

Family: calls

**Symptom:** `cl` inlines a small loop helper where the original calls its out-of-line copy, and the frame comes out a few
slots different around it. The original's copy sets its result register before the loop (`xor al, al` and a `mov al, 1`
where it finds a match) instead of returning from inside it. `CAttractorScanner::ScanForAttractorsInRange` (6060A0, #55)
inlined `CEffectUserList::IsUserType` (copy at 5FE960) with the logging compiler's `weighted=70` against `inlT=74`, and
kept nRight, a loop counter and a pointer in other slots than the original.

**Try:** write the helper the way its copy reads: `bool b = false; for (...) if (...) { b = true; break; } return b;`
instead of `return true;` inside the loop. That raised its cost past the limit, `cl` called 5FE960, and the frame came
right with it, which left only a store order to fix.
