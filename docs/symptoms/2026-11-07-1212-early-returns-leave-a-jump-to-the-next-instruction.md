# Early returns leave a jump to the next instruction

Family: flow

**Symptom:** the original ends a chain of calls with `test eax, eax; jne` to the very next instruction (`75 00`, the
epilogue), and every earlier test jumps to that epilogue too. Android's `p = a(); if (!p) p = b(); if (!p) p = c(); return
p;` gives the chain without the last test, 0xe bytes short. Seen in `CPedIntelligence::FindTaskByType` (`600ee0`, #55),
whose third step is the inlined two-call `FindTaskEventResponseByType`.

**Try:** an early return after each step and `return NULL` at the end: `p = a(); if (p) return p; p = b(); if (p) return
p; p = c(); if (p) return p; return NULL;`. cl knows `eax` is already 0 on the way to `return NULL`, drops the `xor`, and
keeps the empty `jne`. Android's chain followed by `if (p) return p; return NULL;` instead of `return p;` also matched.
