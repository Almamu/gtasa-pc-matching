# A positive test round the body keeps a later test's copy of a shared return

Family: flow

**Symptom:** as in `*an-else-after-the-first-return-keeps-its-copy*`, several `return false`s share one block, but the
original keeps the copy after the second test, not the first. The first test jumps forward to it, and later failures
jump back. In `CTrailer::SetTowLink` (6cfdf0, #281), `!pTractor` jumps forward to the copy after the three status
tests, and the hitch and tow bar failures jump back to it. An `else` after the status test's `return false` keeps
the `!pTractor` copy instead (34 bytes off). Separate early returns and one `||` keep a later copy (248 to 397 bytes
off).

**Try:** write the second test the positive way round, with the rest of the function inside it and one `return false`
after it: `if (!pTractor) return false; if (GetStatus() == STATUS_PHYSICS || ...) { ...; return true; } return false;`.
That matched. The same body under `if (pTractor && ...)`, or with an `else` for the return, didn't.
