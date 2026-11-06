# Scratch registers rotate through a function

Family: locals

**Symptom:** the same instructions with `eax`, `ecx` and `edx` shifted by one all the way down from some point in a function.

**Try:** Find the first pick that differs: everything after follows from it. Measured on 13.00.9466 with a small test, at
`/O2 /Gy /GX /MT`. A value loaded to be pushed takes the next of eax, ecx, edx, going on from the last pick for the whole
function. `sink(r->w); sink(r->x); sink(r->y); sink(r->z); sink(r->u);` gives eax, ecx, edx, eax, ecx. `pair(r->w, r->x);
sink(r->y); sink(r->z);` gives eax, ecx, edx, eax, so a call's own arguments use it up too, last argument first. `lea` of a
stack local takes part as well. So do the words of struct copies, with eax, ecx, edx for each 12-byte copy in `a = b; c = d;
e = f;`. Sums on globals go through it in a less obvious way: `total = ga + gb; other = gc + gd; ga = ge + gf;` loads into
eax, ecx, edx, eax, edx, ecx and leaves its results in ecx, eax, edx, with or without a call in front.
