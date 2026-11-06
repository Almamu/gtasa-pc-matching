# Small exits are copied into each jump

Family: flow

**Symptom:** each arm has its own copy of the end of the function, or arms that should share an exit don't, though the source
has one `return`.

**Try:** Count the exit's instructions. Measured on 13.00.9466 with a small test, at `/O2 /Gy /GX /MT`. `int r; if (a) r =
make(); else if (b) r = pick(1); else r = pick(2);` followed by `return r + 1;`, or `r += state; r *= 3; return r;` (three
instructions and `ret`), puts a copy in all three arms, each scheduled on its own. With `r += state; state = r; return r;`
(four and `ret`), or `pick(r); return r;` (six), the first arm gets a copy and the two `pick`s share the other, with `push 1;
jmp` into `push 2`. With `pick(r); pick(r); return r;` nothing is copied. Only a `jmp` gets a copy: in `int nocopy(int n, int
*p)`, a search ending in `if (!f) return 0;`, the `xor eax, eax; ret` copied into the loop's end is separate from the one the
conditional jumps share.
