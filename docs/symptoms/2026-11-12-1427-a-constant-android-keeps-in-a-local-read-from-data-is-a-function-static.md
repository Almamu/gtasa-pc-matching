# A constant Android keeps in a local, read from .data in the original, is a function static

Family: data

**Symptom:** a draft written from Android is short by a few dozen bytes, with another frame and registers, and the
original reads two ints from unnamed `.data` words (`mov edx, [unk_8d521c]; sub edx, [unk_8d5218]`, `fild [unk_8d5218]`)
where Android has `int startColor = 128; int endColor = 64;` as locals, which cl folds away. The words hold Android's
values (`80h`, `40h`). Seen in `CShadowCamera::MakeGradientRaster` (705d20), 331 bytes off.

**Try:** make them function statics with Android's names and values, `static int startColor = 128;`, and then follow
the asm for the rest instead of Android's text: here the step is `(float)(endColor - startColor) / Height` added each
line (`fild`/`fidiv`, then `fadd`), the loop is `y < Height`, the right end `Width - 1` and the height test `Height < 1`
(`cmp edi, 1`). That matched outright; `--accept` writes the statics' `__local_` aliases to the two labels.
