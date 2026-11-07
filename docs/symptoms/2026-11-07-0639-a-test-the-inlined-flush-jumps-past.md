# A jump into the middle of an inlined function

Family: flow

**Symptom:** `test eax, eax; je` lands in the middle of an inlined `Flush`, just past its own test of the same member, with
no second copy of the rest. Android's `if (p) { if (t) { act; Flush(); } } else Flush();` gives two copies, which don't merge.

**Try:** one call after the `if`, with the other way out a `return`: `if (p) { if (!t) return; act; } Flush();`. The compiler
threads the jump past the test it knows the answer to. `CInformFriendsEvent::Process`, and with that it's small enough to be
inlined where the original inlines it.
