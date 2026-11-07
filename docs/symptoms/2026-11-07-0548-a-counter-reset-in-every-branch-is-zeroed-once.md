# A counter reset in every branch is zeroed once at the top

Family: locals

**Symptom:** the original zeroes a counter register once in the prologue (`xor ebx, ebx` right after `xor ebp, ebp`,
before the first call), and every branch of an `if`/`else if` chain then uses it without setting it. Written as Android has
it, with `ti = 0;` at the start of each branch, cl sets the counter inside each branch and keeps `this` in a register, so the
frame is 4 bytes smaller (`sub esp, 64h` against `68h`). Seen in `CBugstarInterface::ParseParameterLine` (`508f90`).

**Try:** initialise the counter at its declaration, `int ti = 0;`, and drop the per-branch resets (`int i = 0;` likewise,
for the counter set before the first loop). The prologue and frame then matched (#144).
