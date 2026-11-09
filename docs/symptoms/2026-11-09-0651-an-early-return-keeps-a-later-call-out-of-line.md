# An early return keeps a later call out of line

Family: calls

**Symptom:** the original calls a small function of the same file (`CPickup::FindTextIndexForString`, `455500`) from straight
code near the end of a big function, where `cl` inlines it, and nothing else differs. Seen in `CPickups::GenerateNewOne`
(`456f20`, #47). The logging compiler scored the call `early=61 weighted=69` against `inlT=74`.

**Try:** an earlier exit on the way there makes the block rarer. `if (FreeSlot >= NUMPICKUPS) return -1;` inside the
search's last branch, where Android writes `if (FreeSlot < NUMPICKUPS) GetRidOfObjects();` and returns -1 after it, scores
`weighted=75` and matches; the code is the same, as the test after the branch folds. Rewriting the callee changed its own
bytes before it changed the score, and an `else if` chain for the type tests changed the layout.
