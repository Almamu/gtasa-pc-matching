# Float comparisons by their flag test

Family: floats

**Symptom:** a `fcomp; fnstsw ax; test ah, n` with the wrong mask or jump, or an inverted branch you can't place.

**Try:** Read the operator off the mask and the jump. Measured on 13.00.9466 with a small test, at `/O2 /Gy /GX /MT`. Each is
`if (...) v();` with the jump skipping the call, comparing a float argument `x` to a global `c`, or 0: `x < c` is `test ah,
5; jp`, `x <= c` is `test ah, 41h; jp`, `x > c` is `test ah, 41h; jne`, `x >= c` is `test ah, 1; jne`, `x == 0.0f` is `test
ah, 44h; jp`, `x != 0.0f` is `test ah, 44h; jnp`, `!(x < c)` is `test ah, 5; jnp`, and `!(x > c)` is `test ah, 41h; je`. So
`!(x > c)` isn't `x <= c`, and `if (x <= 0.0f) { v(); } else { w(); }` has `jp` to the else block. Also, `x *= 2.0f` is `fadd
st(0), st(0)`.
