# The early exits return the variable, not the constant

Family: flow

**Symptom:** the original returns a local's register (`mov eax, ebp`, with `or ebp, -1` at the top) on its early exits,
where ours returns the constant (`or eax, -1`) and allocates differently all through the function. Seen in
`CAERadioTrackManager::ChooseDJBanterIndexFromList` (4e95e0, #128), whose exit with no banter variations also reads an
uninitialised flag's byte.

**Try:** one `return` of the variable at the end, with the rest nested: `Int32 Index = -1; if (List[Station][0] !=
NUM_AUDIO_TRACKS) { ... for (...) { ...; if (!bDuplicateTrack) break; } if (bDuplicateTrack) Index = -1; } return
Index;` matched, with `Bool8 bDuplicateTrack;` uninitialised. Early `return -1;`, `return Index;`, a `return` inside the
loop and `return bDuplicateTrack ? -1 : Index;` all missed by 140 to 190 bytes.
