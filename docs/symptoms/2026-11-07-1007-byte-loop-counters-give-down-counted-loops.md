# Byte loop counters give down-counted loops

Family: loops

**Symptom:** the original runs a constant-count loop with a second register (or stack slot) counting down to zero,
`dec ebp / jne`, beside the index it uses, where ours compares the index, `inc esi / cmp esi, 0Ch / jl`, and has a smaller
frame. `CMenuManager::ProcessStreaming` (573cf0) streams the map's 12x12 sections in two such loops.

**Try:** an `int16` or `uint8` loop counter. Both matched there with `int32` arguments to `CRadar::RequestMapSection`;
`uint8` is Android's (its `Menu_MapUpdate` has the same loops), so that one was kept. `!=` and an `int32` declared outside
the loop didn't help.
