# Early returns: one test each, or one test for all

Family: flow

**Symptom:** a chain of tests that all `return NULL` compiles with the shared `xor eax, eax` epilogue in the wrong place:
the original's sits straight after the tests in `CGroupEventHandler::ComputeResponsePedFriend` (5fb2d0) and after the
`switch` in `ComputeResponseSexyPed` (5fb390), and Android's nested `if`s give neither.

**Try:** PedFriend matched with one `if (...) return NULL;` per test, in Android's order; SexyPed with a single
`if (IsMember || pPedGroup == playerGroup || playerGroup.IsMember) return NULL;` before the `switch`. Trying both forms
on a function like these is quick, and `if (A && B) { ... } else return NULL;` or `if (A || B) return NULL; else {...}`
gave neither layout (#56).
