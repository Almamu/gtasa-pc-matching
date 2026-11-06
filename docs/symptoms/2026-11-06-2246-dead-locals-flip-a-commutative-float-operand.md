# Dead locals flip a commutative float operand

Family: floats

**Symptom:** one `fld a; fmul b` has its operands swapped against the original, or flips when you edit something unrelated in
the function.

**Try:** Try adding 1 to 7 dead locals at the top: some ties are broken on a number cl gives each local, modulo 8. Measured
on 13.00.9466 with a small test, at `/O2 /Gy /GX /MT`. With `inline float Inner(const V3 &a, const V3 &b)`, three products
added up, `float fn() { int d0 = 0; ...; V3 *p = one(); V3 *q = two(); return Inner(*p, *q); }` has the last term as `fld
[eax]; fmul [esi]` for any number of dead locals from 0 to 33, except 6, 14, 22 and 30, where it's `fld [esi]; fmul [eax]`.
Pointers from globals act the same. `int d;` with no store, dead locals after `p` and `q`, and `p` and `q` as copies of
parameters never flipped. The dead locals are only a probe: once you know the number, give the function that many real
locals.
