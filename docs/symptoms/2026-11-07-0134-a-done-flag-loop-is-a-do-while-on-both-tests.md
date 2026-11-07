# A loop on a `done` flag can be a `do`/`while` on both tests

Family: loops

**Symptom:** yours keeps a flag in a register (`push ebx` ... `xor bl, bl`) and tests it at the top of the loop, and the
original has no flag: each test in the body jumps straight back to the loop's head, and the last one falls out of it.
Seen in `FxManager_c::FreeUpParticle` with Android's `bool8 done = false; while (!done) { ...; if (!pFxSys->m_mustCreatePrts)
done = ...->FreePrtFromSystem(pFxSys); }`.

**Try:** `do { ... } while (pFxSys->m_mustCreatePrts || !pFxSys->m_bpPtr->FreePrtFromSystem(pFxSys));`, which matched (#81).
