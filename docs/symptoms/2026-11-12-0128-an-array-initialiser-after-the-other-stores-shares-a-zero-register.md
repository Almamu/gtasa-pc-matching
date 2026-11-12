# An array initialiser after the other stores shares the zero register

Family: order

**Symptom:** the original keeps 0 in a callee-saved register (`xor ebx, ebx`) and uses it for the zero entries of a local
`RwImVertexIndex indices[5] = {0, 1, 2, 3, 0}` and for later `(void *)FALSE` / `NULL` arguments (`push ebx`), while the
non-zero entries are immediates stored early; ours stores every entry as an immediate at the top and pushes `0`. Seen in
`CShadowCamera::DrawOutlineBorder` (`705790`, #298).

**Try:** declare the initialised array after the statements that set up the other locals (there, after each vertex is set
in full), not at the top: `cl` then emits its zeros late enough to share the register with the calls' zero arguments. The
vertices set field by field in each vertex's own order (x, y, z, colour, 1/z) took it from 67 differing instructions to 21,
and the late array to a match.
