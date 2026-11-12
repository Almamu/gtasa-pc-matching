# A later local's signedness turns an earlier loop's base and index round

Family: locals

**Symptom:** the stores of one loop come out as `[eax + esi + 0x4e]`, the reloaded member pointer as the base, where the
original has `[esi + eax + 0x4e]`, the strength-reduced `j * sizeof` as the base, and every other instruction of a long
function is the original's. Nothing in that loop's own source moves it. In `BreakObject_c::SetBreakInfo` (59d7f0, #203)
the first loop's four `m_groups[j].field = ...` stores were swapped; its last loop, with the same indexing, wasn't.

**Seen:** the order is decided over the whole function. Cut down to the first loop alone in a scratch file, cl gives the
original's order. In the real function, removing the second loop, or any five of its nine colour stores, gave the
original's order too, and adding four more `m_groups[groupId]` stores to the cut-down one turned it back. 1-34 extern
declarations ahead of the function changed nothing, so it isn't the symbol count of #693. What fixed it was the type of
a local in the second loop: `uint32 triId = m_groups[groupId].m_numTris;` (or `uint32 v1, v2, v3` for the vertex
indices) matches, where Android's `int32` gives the swap, and `uint16` changes hundreds of bytes. Like `CAETrackLoader::GetDataStream`'s
`unsigned int size` in [decompiling.md](../decompiling.md#registers-locals-and-the-stack-frame-locals).

**Try:** when a loop's base and index are the other way round and its own source has no lever, flip the signedness of
each `int` local elsewhere in the function, one at a time, before anything else. It's a FAKEMATCH where Android has the
other type (#2012).
