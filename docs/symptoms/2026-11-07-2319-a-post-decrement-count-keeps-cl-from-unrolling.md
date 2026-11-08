# A post-decrement count keeps cl from unrolling

Family: loops

**Symptom:** the original walks an array once per element after the first with `cmp eax, 1` / `jle`, `lea edi, [eax - 1]`
and a `dec edi` / `jne` loop, where cl unrolls the loop four times (`cmp eax, 4` / `jl` and four copies of the body).
Seen in `_rpD3D9GetMinMaxValuesV3d` and `V2d` (#341, `d3d9vertexdeclaration.c`, 755830 and 7558f0), whose pointer only
advances at the end of the body, so the first element is compared with itself.

**Try:** `while (numElements-- > 1)`. `for (i = 1; i < numElements; i++)`, `for (i = 0; i < numElements - 1; i++)` and
`for (i = numElements - 1; i > 0; i--)` were all unrolled, and `while (--numElements > 0)` gave `dec eax` / `test eax, eax`.
Both functions then matched (V3d also needed its first two copies written field by field, as `*min = *src` on an RwV3d
went through `esi` and `edi`).
