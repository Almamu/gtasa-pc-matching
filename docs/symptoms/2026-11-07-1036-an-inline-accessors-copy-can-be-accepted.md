# An inline accessor's copy between a file's functions can be accepted

Family: calls

**Symptom:** an unreferenced placeholder in the middle of a chunk (`sub_5B6DD0`, 5b6dd0, in FileLoader_overlay.cpp)
whose body is a one-line inline of a class a function nearby uses (`CTxdStore::SetParentTxdSlot`, inlined in
`CFileLoader::LoadTXDParent`).

**Try:** once the inline is in its header and the file uses it, `try-func.py` lists its out-of-line copy
(`?SetParentTxdSlot@CTxdStore@@SAXHH@Z`) among the file's symbols, and it compares and accepts at the placeholder's
address like any function.
