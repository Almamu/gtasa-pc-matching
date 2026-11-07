# Arms that differ in a stored constant

Family: flow

**Symptom:** `mov g, 0` ahead of a jump, then a second store of the other value over it: `cmp ecx, eax; mov g, 0; je; mov g,
eax`.

**Try:** Write it as an if/else, as that's what it comes from. Measured on 13.00.9466 with a small test, at `/O2 /Gy /GX
/MT`. `if (k == 1) { state = 0; end1(); } else { state = 1; end1(); }` gives that shape, as though it were `state = 0; if (k
!= 1) state = 1; end1();`.
