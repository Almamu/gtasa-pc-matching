# A result local before a switch loads ahead of the table

Family: flow

**Symptom:** `or eax, -1` or `xor eax, eax` above a `switch`, with the selector in `ecx`, where yours has it at the default
and the selector in `eax`.

**Try:** Use a local, set before the `switch`. Measured on 13.00.9466 with a small test, at `/O2 /Gy /GX /MT`. `int r = -1;
switch (x) { case 0: r = 7; break; ... } return r;` gives `mov ecx, x; or eax, -1; cmp ecx, 4; ja`, and each case gets its
own `ret`, and returning from the cases gives `mov eax, x; cmp eax, 4; ja` with `or eax, -1` at the default. `int *t = 0; ...
t = pa(); break;` puts `xor eax, eax` above its compare chain the same way, where returning from the cases leaves it on the
way out.
