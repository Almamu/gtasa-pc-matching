# VC6: each inlined helper's locals get a frame region of their own, sibling blocks share one slot

Family: frames

**Symptom:** a RenderWare function that writes a file header field by field through `&v` calls has a 0x30-byte frame in
the original, with the second header's first four fields in the first header's four slots (in reverse order), each other
field in a slot of its own, and a few values ('B', 'M', the palette pointer, one palette entry) in the arguments' slots.
Written with Android's sibling blocks (`{ RwUInt32 v = ...; RwStreamWriteInt32(stream, &v, 4); }`), VC6 gives every `v`
the same 4 bytes (`push ecx`); with every field a local of the function, 0x50 bytes. Seen in `RtBMPImageWrite`
(7ce990, rtbmp.c, 538 bytes off).

**Try:** a block (or a static helper, which VC6 inlines) per header with a local for each field declared at its top:
the two blocks overlap each other, fields inside one block don't. Matched with Android's BMPWriteFileHeader and
BMPWriteInfoHeader as static helpers; one field still needed an odd placement (FAKEMATCH #1934). The palette loop
indexing a palette pointer (`rpPal[i].blue`) gave the original's strength-reduced pointer in an argument slot and the
count in a register, where `rpPal->blue; rpPal++` keeps the pointer in a register and the count in memory.
