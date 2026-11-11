# Two spellings of MIN stop a clamp's jump threading

Family: flow

**Symptom:** a `MAX(lo, MIN(hi, x))` clamp in the original tests the upper bound twice on one path (after the lower-bound
test passes it compares `1.0` with x again before storing), where cl, given the macros, threads that path past the
second test (or, with `MIN(x, hi)`, compares x first).

**Try:** spell the condition's MIN and the result's MIN differently so cl can't see they're the same test, e.g.
`x = 0.0f > (1.0f >= x ? x : 1.0f) ? 0.0f : (1.0f < x ? 1.0f : x);`. In `CAEPedAudioEntity::Service` (4e2ee0) that gave
the original's shape for four clamps (36 differing instructions to 13) but not its first test's `test ah, 5; jnp`, so
the macro the original used is still unknown (ClothesBuilder.cpp's CLAMP8, #795, is another such guess).
