# A local only shifts the registers if it survives

Family: locals

**Symptom:** `eax`, `ecx`, `edx` are one pick behind or ahead of the original from an argument onwards, and you're looking
for the extra local that does it.

**Try:** Look for one used twice or across a call. Measured on 13.00.9466 with a small test, at `/O2 /Gy /GX /MT`. `int t =
r->w; sink(t); sink(r->x); sink(r->y);` is byte for byte the same as `sink(r->w); ...`, as is a local for a nested call's
result: `int t = pick(r->w); sink(t);`. With `total = t;` at the end, or `make();` between the read and `sink(t)`, `t` goes
in `edi`, the load leaves the rotation, and the next two take eax, ecx where they took ecx, edx.
