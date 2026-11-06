# A C global can't share its asm label's name

Family: tools

**Symptom:** `build.py --link-only` fails with `multiple definition of '_rwPluginRegFreeListBlockSize'`, in the asm's
`008dcf10_unk_8dcf10.obj` and in our object's `.unused`. RenderWare's C names aren't decorated, so a global defined in C
(`RwInt32 _rwPluginRegFreeListBlockSize = 64;`) has the same symbol as the asm's label for it, and the compiled copy stays
external after its section is set aside. A game global doesn't hit this, as its C++ name differs from the label and goes
through `config/aliases/`; nor does a C global whose label is still a placeholder (`toolkitRegEntries` at `unk_c9a6e4`).
Making it `static`, as Android has it, runs into #404 instead (`build.py` stops with a `KeyError` on one of the file's
functions).

**Try:** declare it `extern` without a definition and say why in a comment, as `batkreg.c` (#376) does for
`_rwPluginRegFreeListBlockSize` and `_rwPluginRegListPreallocBlocks`. The functions using it still compare and link; only
the check of its initial value is lost.
