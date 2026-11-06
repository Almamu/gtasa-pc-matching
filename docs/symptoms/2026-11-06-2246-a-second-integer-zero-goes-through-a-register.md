# A second integer zero goes through a register

Family: data

**Symptom:** `xor eax, eax; mov a, eax; mov b, eax` where you have immediates, or a lone `mov g, 0` where you'd expect the
`xor`.

**Try:** Count the zero stores of each type. Measured on 13.00.9466 with a small test, at `/O2 /Gy /GX /MT`. One `ig = 0;` is
`mov ig, 0`, while two or three take `xor eax, eax` and a register store. A `float` never does: `fg = 0.0f; fh = 0.0f; ig =
0; ih = 0;` is immediates for the floats and the `xor` for the ints. Copying a float global, `fg = fh;`, is `mov eax, fh; mov
fg, eax`, with no `fld`.
