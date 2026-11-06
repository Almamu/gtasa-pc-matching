# An inlined dot product's terms come out in another order

Family: floats

**Symptom:** a function that inlines `DotProduct` differs only in the order its three products are summed. In
`CColSphere::IntersectRay` (`40ff20`), with `vp`'s components on the x87 stack, the original sums x, z, y (`fld st(2) / fmul
[edi]`, `fld st(1) / fmul [edi + 8]`, `fld st(2) / fmul [edi + 4]`), and Android's `2.0f * DotProduct(vp, w)` gives x, y, z: 4
bytes off. Writing the dot product out changes the order of `vp.MagnitudeSqr()`'s squares beside it as well, unless the y term
comes first.

**Try:** the terms written out in another order. Of 168 variants (each order, either operand first, seven ways of writing the
magnitude), only `2.0f * (vp.y * w.y + vp.x * w.x + vp.z * w.z)` matched, with either operand first. It's a FAKEMATCH (#454). A
`DotProduct` defined in y, x, z order gives the same out-of-line copy (`40fdb0`) as Android's x, y, z one, so that copy can't
tell which order the header had. Other inlined dot products would. The radius has to be loaded first, with Android's
`const float r = m_fRadius;`, or the function is 5 bytes longer.
