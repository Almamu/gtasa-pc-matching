# Big frames don't sort slots by size first

Family: locals

**Symptom:** an `int` sits below a `char` in a function with a big array, against the usual smallest-first order.

**Try:** Count references: with a big enough frame, a much-used local goes lower than a smaller one. Measured on 13.00.9466
with a small test, at `/O2 /Gy /GX /MT`. `char buf[N]; char b; int i;` with `b` used once and `i` ten times gives b, i, buf
from the bottom for `N` of 0x40 and 0x7a, where `b` is at `esp - 0x81`, and i, b, buf for 0x7c and 0x90, so the switch is a
little above 0x80 bytes. This one pair is all that was measured, so the exact formula isn't known.
