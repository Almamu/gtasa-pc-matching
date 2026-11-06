# Comparing a whole SDK object with the game at once

Family: tools

**Symptom:** a RenderWare chunk where it isn't clear which functions are the file's, or whether the game's bytes are
the SDK's.

**Try:** read each function symbol's section out of the SDK object with `tools/coff.py`, zero the bytes its relocations
cover, and compare with `build/gta_sa.exe` at the function's address. All 13 of `babintex.obj`'s functions were the
game's bytes, at `804550`-`804e60`, which also confirms the file's members and their order: its static
callbacks (`addNativeTextureSize`, `countTexturesInDictionary`, `writeNativeTexture`, `destroyTexture`) are storage class 3
in the object (#370). `fdiff.py` with our object then shows the whole difference per function, which is quicker than
`try-func.py`'s first-difference listing for a function that's going to stay a draft.
