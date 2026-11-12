# An index stepped down in place keeps its register

Family: locals

**Symptom:** the original subtracts a base from an index in its own register (`sub esi, 4E20h`), passes it to the tests,
and adds the base back for the last call (`add esi, 4E20h; push esi`), with each such block ending in its own epilogue.
cl, with a new local per kind (`int32 txd = index - RESOURCE_ID_TXD;` ... `RemoveModel(txd + RESOURCE_ID_TXD)`), computes
it with a `lea` into another register, and every register from the loop on differs. Seen in
`CStreaming::RemoveLeastUsedModel` (40cfd0, #10). Android's `f(index - BASE)` arguments with `RemoveModel(index)` also
used a `lea`.

**Try:** step the index itself: `index -= RESOURCE_ID_TXD; if (CTxdStore::GetNumRefs(index) == 0 && ...)
{ RemoveModel(index + RESOURCE_ID_TXD); return true; }`. That matched, together with the loop's skipped entries taking
their own step back (`if (pToDelete->IsFlagSet(ignoreFlags)) { pToDelete = pToDelete->GetPrev(); continue; }`, or the
same as an if/else with the step in both arms; a `for` with the step in its header didn't).
