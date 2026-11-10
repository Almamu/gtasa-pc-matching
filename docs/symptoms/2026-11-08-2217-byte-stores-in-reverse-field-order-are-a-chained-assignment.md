# Byte stores in reverse field order are a chained assignment

Family: order

**Symptom:** the original stores a struct's bytes from the last field to the first (`mov byte ptr [esp + 37h], 0`,
`[esp + 36h], 0FFh`, `[esp + 35h], 0FFh`, `[esp + 34h], 0FFh` for a, b, g, r), where separate assignments in field
order come out in field order. Seen in d3d9dxttex's `_rwD3D9DecompressDXT3` and `DXT5` (`81ea70`, `81edc0`, #341),
building the mask that clears a texel's alpha, and the explicit alpha's colour (`[esp + 62h]`, `61h`, `60h`).

**Try:** `col.a = 0; col.r = col.g = col.b = 0xff;`: cl evaluates the chain right to left and stores b, g, then r, as
the original does. In the same functions the mask's colour shares col_0's slot, as the source reuses `col_0` for it
(`col_0.a = 0; col_0.r = col_0.g = col_0.b = 0xff; alphazero = *(RwUInt32 *)&col_0;`); with a colour of its own cl gave it
a slot of its own and moved every other.
