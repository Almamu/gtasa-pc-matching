# An Android label can sit on the wrong function

Family: tools

**Symptom:** `try-func.py` says `?GetEntryExitIndex@CEntryExitManager@@SAHPBDEE@Z went to ZN17CEntryExitManager13LinkEntryExitEP10CEntryExit`
though the bytes match. The label at `43efd0` says `LinkEntryExit`, but the code is `GetEntryExitIndex`: the real `LinkEntryExit` is
`sub_43F050`, which calls it. `CCamera__isSphereVisible_Internal` fails the same check on case alone, and the IDA-style labels
`?getId@CTaskSimpleUninterruptable@@UAEI@Z`, `?clone@...` and `CQuadTreeNode___unkFunc` on the name.

**Try:** rename the label inside the files in `asm/` that use it, and in `config/labels/` if it's there, and leave the file's name
alone, as `config/link.txt` goes by it. Then run `build.py` before comparing.
