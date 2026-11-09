# Members of a class template count, even where they're never used

Family: locals

**Symptom:** adding inline members to `CStore` in `src/Game/Templates/Store.h` (Android's `SetItemsUsed` and
`ForAllItemsUsed`, or all five of Android's) for `CModelInfo::ShutDown` made the full build differ by 4 bytes in
`CEventHandler::ComputePotentialPedCollideResponse` (`4c2610`): `mov ebp, [esp + 14h]` and `mov edi, [esp + 34h]`
swapped. EventHandler.cpp includes Store.h through ModelInfo.h and never instantiates `CStore`'s new members. Two, three
and five members gave the same 4 bytes; making `m_nextItem` public instead, with no new member, gave none.

**Try:** a class template's member declarations shift the symbol numbers of every file that includes it (as in
symptoms/2026-11-07-0510), instantiated or not. Check the full build, not only `try-func.py` on the file you changed;
`try-func.py` on the flipped file compares against the failed build and says `matches`. ShutDown went in as FAKEMATCH #1348.
