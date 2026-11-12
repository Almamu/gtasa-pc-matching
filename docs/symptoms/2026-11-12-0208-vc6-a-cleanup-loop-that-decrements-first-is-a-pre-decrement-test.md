# A cleanup loop that decrements before its first test is `while (--n >= 0)`

Family: loops

**Symptom:** a RenderWare function built with VC6 frees what it allocated so far when a later allocation fails, and the
original's loop is `dec edi; js done; loop: mov ecx, [esp + edi*4 + N]; push ecx; call ...; dec edi; jns loop`, where
VC6 gives `test edi, edi; jle done; loop: mov ecx, [esp + edi*4 + N-4]; dec edi; ...; test edi, edi; jg loop` from
Android's `while (mipLevel-- > 0)`. The registers of the whole function can differ with it: in
`TextureRasterDefaultBuildMipmaps` (7f5140, batextur.c) esi and edi were swapped from the first instruction (276 bytes).

**Try:** `while (--mipLevel >= 0)`, with the index signed. It matched `TextureRasterDefaultBuildMipmaps` (with no other
change) and was half of `TextureDefaultMipmapRead` (7f4ae0) matching, the other half being its `if (rasterFlags &
rwRASTERFORMATAUTOMIPMAP)` arms in the original's order (docs/symptoms/2026-11-12-0022-vc6-lays-out-the-if-arm-first.md).
