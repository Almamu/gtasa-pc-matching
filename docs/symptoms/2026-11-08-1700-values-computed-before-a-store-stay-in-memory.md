# Values worked out before a store through a pointer stay in memory

Family: order

**Symptom:** the original keeps a CVector temporary in stack memory where yours loads its members straight from the
global they were copied from: integer `mov`s copy two floats to the stack early (`mov edx, [esi - 0x18]` /
`mov [esp + 0xb4], edx`), a difference is worked out and stored as three floats, and only after some stores through a
pointer (`fstp [edi + 0x1c]`, `mov [edi + 0x18], edx`) are they read back for a dot product. Yours is shorter and reads
the global after the stores. Seen in each corner of `CShadows::RenderStoredShadows`'s water pass (`70a960`, #299).

**Try:** compute the values into locals before the statements that store through the pointer, so the temporaries are
built before the stores and have to outlive them: `float U = (DotProduct(CVector(x, y, 0.0f) - Coors, CVector(SideX,
SideY, 0.0f)) * (1.0f / SideSqr) + 1.0f) * 0.5f; float V = ...;` and then `RwIm3DVertexSetRGBA`, `SetU(U)`, `SetV(V)`,
`SetPos`. Written inside the `Set` macros it was 0xd0 bytes short; this way it came out the original's size and code,
but for scheduling.
