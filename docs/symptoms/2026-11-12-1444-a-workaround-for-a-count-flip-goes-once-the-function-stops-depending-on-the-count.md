# A workaround for a count flip goes once the function stops depending on the count

Family: order

**Symptom:** a function that used to flip with header declaration counts (a `lea eax, [ecx+edx]` against `[edx+ecx]`,
two loads in swapped registers) carries a source form that differs from Android's for no reason the asm shows: a
reordered integer sum, a factored `(a + b) * 10`. `CStats::FindCriminalRatingNumber` (559080, also inlined in
`FindCriminalRatingString` 55a210, #1259) had its sum written in a PC-only order from #169 on.

**Try:** once a 0-64 declaration sweep (`helpers/cntfrag/nsweep.py`) shows the function matches at every count, put
Android's text back: Android's sum order (`... + A * 10 + F * 10 + ... + Score / 5000`) and its enum names now match at all
65 counts, with nothing else in the unit moving. Check other "PC writes it in another order" comments in pad-tuned units
the same way.
