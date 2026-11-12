# VC6: a do/while behind a count test, written so cl 13 wouldn't unroll a for, is a plain for loop

Family: loops

**Symptom:** a RenderWare draft that loads the count and tests it before anything else (`mov eax, [esp + 4]; sub esp,
1ch; test eax, eax; jle`) where the original clears the index first and stores it before the test (`sub esp, 1ch; mov
ecx, [esp + 20h]; xor eax, eax; test ecx, ecx; mov [esp], eax; jle`). The draft has `if (n > 0) { i = 0; do { ... }
while (++i < n); }`, written because cl 13 unrolled the `for` four times.

**Try:** `for (i = 0; i < n; i++)`. VC6 doesn't unroll it. A pointer stepped at the end of the body (`matrixWeightsMap++`)
goes in the for's increments after `i++` to get the original's `inc eax; add ebp, 10h` order at the loop's foot
(2026-11-12-0022-vc6-for-increments-order-the-induction-updates). Seen in `_rpD3D9SkinGenericMatrixBlend2Weights`
(7ca410), whose prologue and loop tail then match; `_rxD3D9SkinInstance`'s two-stream do/while (7c8d60) compiles the
same as the for under VC6, and the for is the natural form there too.
