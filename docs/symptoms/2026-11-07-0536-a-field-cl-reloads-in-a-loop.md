# A field that cl reloads in each pass of a loop

Family: loops

**Symptom:** a search loop compares its counter with a struct's count read again in each pass (`mov ebp, [ecx]` /
`cmp esi, ebp` in the loop), where the original reads it once before the loop into a register and uses that register
after it too. `_ReqAddEntry` (`80f4b0`, #381), with `_ReqSearch4Cluster`'s `for (n = 0; n < req->numused; n++)` inlined.

**Try:** copy the count into a local before the loop (`RwUInt32 numused = req->numused;`). `_ReqAddEntry` matched, and
`_ForAllNodeReqsAddOutputClustersAndBuildContinuityBitfields` went from 99 lines of difference to 14, as a FAKEMATCH (#822).
