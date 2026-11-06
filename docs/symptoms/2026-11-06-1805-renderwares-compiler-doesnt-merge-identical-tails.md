# RenderWare's compiler doesn't merge identical failure tails

Family: flow

**Symptom:** a RenderWare function from Android's source matches but for one block: two failure paths with the same code
(`RwTextureSetMipmapping(mipmapState); RwTextureSetAutoMipmapping(autoMipmapState); return NULL;` after each of
`RwTextureStreamRead`'s two `_rwStringStreamFindAndRead` calls) each have their own copy in the game, where `cl` keeps the
second and jumps to it from the first, so the function comes out 0x1c bytes short (0x1e3 against 0x200). The SDK's
`babintex.obj` (48 build 9044) has the game's bytes (#370).

**Try:** nothing found that doesn't bend the source, so it stays a draft. A function `try-func.py` reports as short, with
a `je` straight into a block that ends like the one before it, is probably this.
