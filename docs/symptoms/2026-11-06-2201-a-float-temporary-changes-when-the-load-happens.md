# A float local moves the load of the other operand

Family: order

**Symptom:** in `a += x / y` on an unsigned `a`, yours has `mov ecx, a` ahead of the `fdivr` and the original has it after, with the two
lines swapped and nothing else different.

**Try:** give the quotient a `float` of its own, or cast it, and the `fdivr` comes first. `CTimer::Update` matches with a local `float frameDelta`,
and with `a += (float)(x / y)`, not with `a = a + x / y` or `a = x / y + a`. The local is issue #481's FAKEMATCH, as it's not clear either is what the original says.
