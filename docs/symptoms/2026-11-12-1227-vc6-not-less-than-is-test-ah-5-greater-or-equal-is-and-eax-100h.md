# VC6: `!(a < b)` is `test ah, 5; jnp`, `a >= b` is `and eax, 100h`

Family: floats

**Symptom:** a RenderWare loop condition on two floats compiles to `fld a; fcomp b; fnstsw ax; and eax, 100h; jne`
where the original has `test ah, 5; jnp` (2 bytes shorter, and the loop goes on for a NaN). Seen in
`RpTriStripMeshTunnel` (75b780, bameshop.c), whose Android text is `} while (coeff >= minCoeff && ...);`.
`minCoeff <= coeff` gives `test ah, 41h; jp`.

**Try:** `!(coeff < minCoeff)`, as docs/symptoms/2026-11-08-1940-* found for cl 13: VC6 gives the original's
`test ah, 5; jnp`. The two differ only for a NaN, so the binary shows which one the source had.
