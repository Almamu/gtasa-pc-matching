# A local for a size used twice can fix a whole function's registers

Family: locals

**Symptom:** a long RenderWare function compiles with the right instructions but `esi` and `edi` swapped all through it,
and the game computes a size once into a register after a call (`mov esi, [ebp + 38h]`, `add esi, esi` straight after an
index buffer's `Lock`), where cl computes it twice, once for the read and once for the check after it. Seen in
`_rpGeometryNativeRead`: `bytesRead = RwStreamRead(stream, indices, totalNumIndex * sizeof(RwUInt16))` and
`if (bytesRead != totalNumIndex * sizeof(RwUInt16))`.

**Try:** compute it into a local after the call, `indicesSize = resEntryHeader->totalNumIndex * sizeof(RwUInt16);`, and
use that in both. Every register of the function then came out as the game's (#348). The function is still a draft for
other reasons.
