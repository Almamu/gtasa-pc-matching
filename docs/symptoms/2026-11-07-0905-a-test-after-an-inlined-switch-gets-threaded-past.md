# A test after an inlined switch gets threaded past

Family: flow

**Symptom:** after an inlined function with `switch (x) { case 2: ... }`, the original goes to `cmp ecx, 4` from every path, and
yours jumps straight past it from the `case 2` path, with the test itself moved far down.

**Try:** Read the value again rather than use the variable. `cl` knows `rule` is 2 on that path, so `if (rule == 4)` is
threaded away, and in `GetListOfComponentsNotUsedByRules` (`4c7e50`) `if (((mask >> 12) & 0xf) == 4)` matched, with `rule` being
that same expression, in the same register in the end. Turning the test round (`if (rule != 4) ... else return 0`) and four
shapes of `IsValidCompRule` didn't help. It's a FAKEMATCH (#832).
