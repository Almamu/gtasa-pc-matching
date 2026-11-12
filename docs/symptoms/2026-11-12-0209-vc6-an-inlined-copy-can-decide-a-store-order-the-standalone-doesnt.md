# The copy VC6 inlines elsewhere can decide a store order the function's own bytes don't

Family: order

**Symptom:** a small RenderWare function made of stores (`RwTextureCreate`, 7f37c0, batextur.c) is a few bytes off
under VC6 in every order tried for its stores, and the same body inlined into a caller in the same file
(`TextureDefaultMipmapRead`, 7f4ae0) differs in those stores too. The inlined copy comes out in another order than the
standalone one in the original (the standalone keeps its zero in eax, the inlined copy uses immediates), so it's a
second, independent view of the same source.

**Try:** measure the caller and the function together when changing the order. Android's order (dict, name, mask,
raster, filterAddressing, refCount, the addressing and filter macros) matched the inlined copy but was 25 bytes off
standalone; of 160 orders measured standalone, the best was 6 bytes off and none matched the inlined copy. Android's order with
`refCount = 1` one statement earlier, before `filterAddressing = 0`, matched both. The function's body has to be
compiled in the matching build for the caller to inline it, even while its own row is a draft.
