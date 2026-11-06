# Accumulators get registers in update order

Family: locals

**Symptom:** several values updated in a loop have the right code but swapped callee-saved registers.

**Try:** Reorder the updates in the loop body: the first one updated gets the first register. Measured on 13.00.9466 with a
small test, at `/O2 /Gy /GX /MT`. `for (...) { s += v[i]; x ^= v[i]; o |= v[i]; }` gives s, x, o in edx, esi, edi. Moving `o
|= v[i];` to the front gives o, s, x the same three.
