# cl makes an and with 0xFFFF7FFF a byte and

Family: locals

**Symptom:** the original has `and eax, 0FFFF7FFFh` on a value it then stores, and `cl` has `and ah, 7Fh` (or `and ch, 7Fh`)
for `x &= ~0x8000`, `x & 0xffff7fff` or `_mm_getcsr() & ~0x8000` alike. Seen in `D3D9DeviceSystemStop` (#341), clearing
MXCSR's flush-to-zero bit.

**Try:** the whole read-modify-write in one `__asm` block (`stmxcsr`, `mov eax`, `and eax, 0FFFF7FFFh`, `mov`, `ldmxcsr`),
a FAKEMATCH (#993). `cl` gave it no frame for that. `_mm_getcsr`/`_mm_setcsr` work as intrinsics declared by hand with
`#pragma intrinsic` (there's no xmmintrin.h in deps), and emit `stmxcsr`/`ldmxcsr` in place.
