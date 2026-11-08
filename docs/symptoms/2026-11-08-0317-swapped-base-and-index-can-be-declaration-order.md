# Swapped base and index can be the order two locals are declared in

Family: locals

**Symptom:** `buffer[offset]` reads come out as `[esi + edi]` where the original has `[edi + esi]`, in a function that isn't
moved in the cracked exe. `CReplay::CreatePlayerPed` (`45d540`) was left a draft for this in #1052, with `uint8 *pBuffer =
Buffers[Slot]; uint32 Offset = 0;`.

**Try:** declare them the other way round, `uint32 Offset = 0; uint8 *pBuffer = Buffers[Slot];`: it matched (with its callee
`DealWithNewPedPacket` compiled above it, which fixed the other difference, a store scheduled late). So before putting a
swapped base and index down to rewritten bytes, check the cracked exe at that instruction and try the declaration order.
