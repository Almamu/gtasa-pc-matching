# A last test of the function, as an early return

Family: flow

**Symptom:** the original tests `x > 25.0f` with `fcom; fnstsw ax; test ah, 41h; je` to skip the last block of the
function, where Android's `if (distToCam <= 25.0f) { ... }` gives `test ah, 41h; jp`: the same bytes but for the jump's
opcode. Seen in `CHeli::SearchLightCone` (6c58e0, #277).

**Try:** `if (distToCam > 25.0f) return;` before the block, which gives the `je`. `if (!(distToCam > 25.0f))` does too,
but reads worse.
