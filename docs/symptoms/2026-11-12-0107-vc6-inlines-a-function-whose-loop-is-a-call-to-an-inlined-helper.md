# VC6 inlines a function whose loop is a call to a helper, not the loop written out

Family: calls

**Symptom:** under VC6 (#1832) a RenderWare function calls one of its file's functions where the original has it
inlined, and the called function's body has a loop that its Android form gets from another function. In batextur.c,
`_rwTextureClose` (7f3d00) called `RwTexDictionaryDestroy` (0xf2 bytes against 0x160), whose body had
`RwTexDictionaryForAllTextures`'s loop written out, with `RwTextureDestroy` as the call in it (cl 13 needed that).

**Try:** Android's form of the callee, calling the helper: `RwTexDictionaryForAllTextures(dict,
(RwTextureCallBack)RwTextureDestroy, NULL);`. VC6 inlines the helper into the callee (which still matches, at its own
address) and then the callee into the caller, where it wouldn't inline the callee with the loop written out. Both
matched. Marking the callee `__inline` also gives the bytes, but it isn't needed.

The same goes for a static helper: `RwTexDictionaryFindNamedTexture` (7f39f0) and `TextureDefaultFind` (7f53d0, which
inlines it twice) matched with Android's static `StringCompare` called from the loop, where the draft had the compare
written out. Two details came from the asm: the caller tests the name's address first (`texture->name &&`), and the
helper ends `if (*cpA == *cpB) return TRUE; return FALSE;` (Android's `return *cpA == *cpB;` leaves a `sete` before the
caller's branch; FAKEMATCH #1875).
