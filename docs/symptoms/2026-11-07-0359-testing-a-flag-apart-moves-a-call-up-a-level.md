# Testing a flag apart moves a call up a level, and the test vanishes

Family: calls

**Symptom:** an inline stays a `call` three `if`s deep, where the original has it inline, and joining the conditions with `&&`
changes nothing.

**Try:** set a flag in the nested `if`s and test it after them. In `InteriorGroup_c::SetupHousePeds`, `GetRandomNumberInRange(0, 100)` is
`weighted=94` against `inlT=74` nested or under `&&`, and 67 under `if (useGangGuys)`, following `if (...) { if (...) useGangGuys = true; }`.
The bytes have no such test, as the jumps go straight past it, so the function matched as it stood. It's a FAKEMATCH (#741).
