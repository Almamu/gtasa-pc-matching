# An unsigned to float conversion tests the sign

Family: floats

**Symptom:** a `fild` followed by `test eax, eax; jge; fadd __real@4f800000`.

**Try:** The value is unsigned: `fild` reads it as signed, and the `fadd` of 2^32 corrects it. Measured on 13.00.9466 with a
small test, at `/O2 /Gy /GX /MT`. `(unsigned int)x / 1000.0f` gives `mov eax, x; fild x; test eax, eax; jge; fadd
__real@4f800000`, then the `fmul`.
