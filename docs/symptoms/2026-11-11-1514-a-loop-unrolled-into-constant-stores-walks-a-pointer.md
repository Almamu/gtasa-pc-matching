# A loop unrolled into constant stores walks a pointer

Family: loops

**Symptom:** the original fills an array with constant stores, fully unrolled, with the constants scheduled through two
registers (`mov eax, 2; mov ecx, 3; mov [a + 2], ax; mov [a + 8], cx ...`), where Android fills it in a short loop over an
index (`a[C * 3] = 0; a[C * 3 + 1] = C + 2; a[C * 3 + 2] = C + 1;`) and `cl` keeps that a loop, whatever the index's type
or the loop's form. Seen in `CShadows::Init` (`706cd0`, #830), for `ShadowIndexList`'s 24 entries.

**Try:** the same loop writing through a pointer that steps: `RwImVertexIndex *pIndex = ShadowIndexList; for (C = 0; C < 8;
C++) { *pIndex++ = 0; *pIndex++ = C + 2; *pIndex++ = C + 1; }`. `cl` unrolls that one, and it matched. The index forms
(an `Int32`, `UInt8`, `C < 24; C += 3`, casts, the stores in another order) stayed loops, 76 to 90 bytes off.
