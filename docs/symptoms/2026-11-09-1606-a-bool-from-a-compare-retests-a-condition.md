# A bool assigned from a comparison re-tests a condition

Family: flow

**Symptom:** a float condition that should be tested once is tested twice: `A` jumps to a block that tests `A` again, and
the two tests of the last term don't share a tail (one is `je fall`, the other `jne nofall`). In
`CEventHandler::ComputePedCollisionWithPedResponse` (4bdb80, #88) the fall test, Android's
`if (mine > K && (theirs <= K || mine > theirs)) bFall = true;`, came out as `mine > K` (jne X), `theirs > K` (jne X),
`mine > theirs` (je fall), then X: `mine > K` again; Android's form and `if (A && B) { if (C) bFall = true; } else if (A)
bFall = true;` both gave one shared tail instead.

**Try:** assign the comparisons to the bool: `if (mine > K && theirs > K) bFall = mine > theirs; else bFall = mine > K;`.
That matched in both of the function's fall tests.
