# A local's signedness swaps base and index elsewhere

Family: locals

**Symptom:** the function matches but for `[eax + ebx]` where the original has `[ebx + eax]`, the same two registers with base
and index swapped, on two loads that have nothing to do with the difference.

**Try:** the type of the other locals. In `CAETrackLoader::GetDataStream` (0x4E0D20, #123) changing `int size` to `unsigned int
size`, a local that only holds an argument for `new`, swapped both loads of `m_pTrackLookupTable[TrackID].PackFile`. A
ternary in the `new` left them swapped too, and the near copy of that code at 0x4E0A70 matches with `int size`.
