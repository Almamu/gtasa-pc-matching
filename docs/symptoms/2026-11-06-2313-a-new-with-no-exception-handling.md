# A new with no exception handling

Family: classes

**Symptom:** `exception handling on one side only`, on `new CAnimBlendClumpData` in `RpAnimBlendAllocateData` (4d5f50): the
original has `_Znwj`, `test eax, eax` and the constructor's call with no `fs:0` and no funclets, where our `/GX` wraps the
constructor so that it can free the memory.

**Try:** `--flags '/GX-'` matches, so the file may have been built without exceptions. `CAnimBlendClumpData() throw();` matches
under the usual flags, and is a FAKEMATCH (#533). Putting the class inside `extern "C"` changed nothing.
