# A byte clamp that compares with 255 twice

Family: flow

**Symptom:** after `__ftol2`, `cmp al, 0xff; ja`, `movzx ecx, al; test ecx, ecx; jle`, `cmp al, 0xff; jbe`, then stores of
255, `al` and 0. `MAX(MIN(255, x), 0)` loses the second compare.

**Try:** `(((x) > 255 ? 255 : (x)) > 0 ? (255 < (x) ? (uint8)255 : (x)) : (uint8)0)` on a `uint8` local is the only form of about
30 that gave these bytes, and it's a FAKEMATCH (#795). The first compare threads straight to the store of 255 only when
it's spelled differently from the second, and the casts keep `al` as what's stored and `ecx` as what's compared as an int.
