# A static array written at several offsets fails the data check

Family: tools

**Symptom:** a function whose bytes match fails with `data at 8 of .bss is at both c02c70 and c02c84` (and `c02c5c`,
`c02c98`...): `CCustomBuildingPipeline::CustomPipeRenderCB` writes the diagonal of a 4x4 float matrix at `c02c70`,
defined in the file as `static RwReal unk_c02c70[4][4];`. The relocations are against the `.bss` section with the offset in
the instruction, and the check keys them on the section and the symbol's value, so each element looks like a different
address for one place.

**Try:** declare it `extern` (`extern RwReal unk_c02c70[4][4];`) instead of defining it: references then go through the
symbol, the accept writes one alias row (`?unk_c02c70@@3PAY03MA,unk_c02c70`), and each element is compared at its offset.
The stores of 1.0f came in the game's order (`[3][3]` first) with a chained assignment, `m[2][2] = m[3][3] = 1.0f`
(`*a-chained-assignment-stores-right-to-left*`).
