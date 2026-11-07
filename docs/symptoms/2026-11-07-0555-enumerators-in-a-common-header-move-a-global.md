# Enumerators in a widely included header can break an unrelated function

Family: data

**Symptom:** `build.py` stops matching in a function far from what you changed, while `try-func.py --all` ends in `0 failed`,
as it compares against the failed build. Adding 20 enumerators to `AnimationId` in AnimManager.h swapped two registers in
`CAEPoliceScannerAudioEntity::FinishedPlayingScannerDialogue` (70 bytes). It's the symbol-number effect of
`*-a-global-address-and-a-constant-share-a-64-slot-order.md`: each enumerator takes a symbol number in every file that sees it.

**Try:** declare them in the file that needs them. TaskInterior.cpp has
`const AnimationId ANIM_INT_SHOP_SHELF = (AnimationId)325;` and so on. To find the header, restore each changed one to
`origin/main` in turn and compile the function that differs: `try-func.py` prints `1 failed` against the failed build when it's
right again.
