# Android's temporaries for an array index swap registers

Family: locals

**Symptom:** a loop body that matches instruction for instruction but with two registers the other way round (`ebp`
for the region and `edi` for the node read from the array, where the original has them the other way round), and a
16-bit value read twice from an array where the original reads it once into a register (`movzx ecx, word ptr [ecx +
edx*2]`, `mov edx, ecx`, `shr edx, 0Ah`). In `CPathFind::DoPathSearch` (`4515d0`, #25), from Android's `const int
iRegionIndex = ...; CNodeAddress *pNodeAddress = pAdjacentNodes[iRegionIndex]; const int iNeighbourIndex = ...;` and
`IsRegionLoaded(pLinkAddress[iNeighbourIndex])` followed by `FindLinkPointer(pLinkAddress[iNeighbourIndex])`.

**Try:** drop the temporaries Android's decompiler made and index the arrays where they're used,
`pAdjacentNodes[pCurrNode->Address.GetRegion()][pCurrNode->IndexAdjacentNodes + Neighbours]` each time, and read a
value used twice into the local Android declares but never uses (`CLinkAddress CandidateLink`), passing that to both
calls. With those and a plain `if (bDontGoAgainstTraffic)` for Android's `== true` (which gives `cmp byte ptr [...], 1`
where the original has `mov cl, [...]; test cl, cl`), the function matched.
