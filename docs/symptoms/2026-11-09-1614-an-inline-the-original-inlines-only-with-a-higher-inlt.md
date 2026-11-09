# An inline that only inlines with a higher /d2inlT in a long function

Family: calls

**Symptom:** `CGeneral::GetRandomTrueFalse()` (General.h's one-line inline over `rand()`) is called out of line (`call;
test al, al`) where the original inlines it (`call _rand; cmp eax, 3FFFh; jl`), deep in the 3 KB
`CFireManager::Update` (`53af00`, #155). Everything else in the function matched. `try-func --flags /d2inlT150` (or 200)
inlines it and the function matches; `/d2inlT120` doesn't. Folding the nested `if`s around the call into one changed
nothing.

**Try:** nothing natural found: the inline's body written out (`CGeneral::GetRandomNumber() < RAND_MAX / 2`) matches and
is a FAKEMATCH (#1261). Something earlier in our version must cost the inliner more than in the original.
