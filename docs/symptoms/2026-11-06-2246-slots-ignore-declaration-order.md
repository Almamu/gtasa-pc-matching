# Frame slots ignore declaration order

Family: locals

**Symptom:** two stack locals have traded places against the original (the same code with `[esp + 4]` and `[esp + 8]`
swapped), and reordering their declarations changes nothing.

**Try:** Change how they're used, not where they're declared. Measured on 13.00.9466 with a small test, at `/O2 /Gy /GX /MT`.
Address-taken locals go from the lowest address up by size ascending, then references descending, then the earlier last
reference. `int p, q, r; take(&r); take(&p); take(&q);` gives r, p, q from the bottom, and `int r, q, p;` gives the same.
`take3(&p, &q, &r)` gives r, q, p, as arguments go right to left. With `take(&p)` once, `take(&q)` three times and `take(&r)`
twice it's q, r, p. On a tie of two references each, `take(&p); take(&q); take(&q); take(&p);` puts q lowest and `q, p, p, q`
puts p lowest: whichever is last used first. `int i; short s; char b;` with `i` used three times is still b, s, i.
