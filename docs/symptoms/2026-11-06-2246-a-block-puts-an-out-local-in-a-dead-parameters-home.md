# A block puts an out-local in a dead parameter's home

Family: locals

**Symptom:** the original passes `lea` of an argument's own slot to a call, with no frame of its own (no `push ecx`), where
yours gives the local a slot.

**Try:** Declare it in a block of its own around the call. Measured on 13.00.9466 with a small test, at `/O2 /Gy /GX /MT`.
`int f(int k) { make(); int r = k + total; total = r; { int out; take(&out); r += out; } return r; }` puts `out` in k's home,
`esp + 8`. Declared at the top, or at the same place with no braces, it gets a slot at `esp - 4`. It has to fit: `int out[2]`
in the same block gets a slot of its own, so the twice-the-size allowance of block scopes doesn't apply to a home. With no
call before the parameter's last use, the home was reused without the block too.
