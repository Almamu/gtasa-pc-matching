# A folded `/ 1.0f` in one statement stops the jump threading of later clamps

Family: flow

**Symptom:** in `CAEPedAudioEntity::Service` (4e2ee0) three hand-spelled clamps later in the function
(`0.0f > (!(1.0f < x) ? x : 1.0f) ? 0.0f : (1.0f < x ? 1.0f : x)`, on other variables and in other branches) match the
original, where the first test's `jnp` is threaded straight to the store of 1.0, as long as the earlier bike clamp's
value is `fRatio = fForwardSpeed;` or `fForwardSpeed - 0.0f`. With `(fForwardSpeed - 0.0f) / 1.0f` (or `* 1.0f`,
`/ 1`, `/ 1.0`) the bike clamp itself matches, since cl folds the divide away and stores the speed, but the three
later `jnp`s now go to the second test (3 bytes). It happens with the bike clamp removed too, so the cause is the
divide by one, not the clamp after it.

**Not moved by:** 1 to 8 valued-local probes, the bike's value through another local, or the later clamps respelled
(MIN/MAX or both tests `1.0f < x` thread both edges, giving 335 bytes; `x > 1.0f` in the retest threads the first edge
right but compares value first, 18 bytes).

**Try:** nothing known yet. Note it when a draft's threading changes after an unrelated statement gets a constant
operand that cl folds.
