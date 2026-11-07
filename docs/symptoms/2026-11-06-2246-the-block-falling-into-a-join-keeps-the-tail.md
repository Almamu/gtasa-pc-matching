# The block falling into a join keeps the shared tail

Family: flow

**Symptom:** one copy of a tail where the original has two, or two where it has one, with a `jmp` into the middle of another
arm.

**Try:** See which arm falls into the join: only that one keeps the tail, and arms that jump there are compared with it and
never with each other. Measured on 13.00.9466 with a small test, at `/O2 /Gy /GX /MT`, with a join too long to be copied
(see [exit copies](2026-11-06-2246-small-exits-are-copied-into-each-jump.md)). `if (k) { one(); end1(); end2(); } else {
two(); end1(); end2(); }` has one copy, in the else arm. `if (k) { one(); T } else if (m) { two(); T } else { three(); }`
keeps both copies of T, and adding T to the last arm gives one copy, there, for all three. If the last arm never reaches the
join (`for (;;)` or `return`), it's laid out after, so the arm before it falls in and keeps the tail. Swapping the first two
arms changes nothing but which call is where. What happens when nothing falls in wasn't measured: in the five shapes tried,
an arm with the tail always did.
