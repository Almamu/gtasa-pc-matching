# VC6: a loop counter whose address is taken keeps the original's imul by the index

Family: loops

**Symptom:** the original reads `data + i * stride` with `mov eax, [esp + 0x10]` / `imul edx, eax` / `add edx, ecx`
at each read in a loop, its counter always in memory; VC6 turns each read into a pointer it steps by the stride
(strength reduction), with the pointers in registers and slots of their own, and the function grows. Seen in
`CalculatePerturbedUVs` (8149e0, effectPipesD3D9.c): 0x1397 bytes against 0x1240.

**Try:** look for an earlier use of the same slot whose address is taken. There it was the element count of
`IDirect3DVertexDeclaration9_GetDeclaration(decl, declaration, &i)`, in the slot the loops' counter uses. Using that
one `RwInt32 i` for the lock loop and every vertex loop (`(UINT *)&i` for the call) took the function to 0x1234
bytes with the original's `imul`s. The final unlock loop's counter is in a slot of its own in the original, so it's
another variable. The same pattern is in `D3D9AtomicDefaultInstanceCallback` (7578c0), whose stream loops' counter
is GetDeclaration's count too.
