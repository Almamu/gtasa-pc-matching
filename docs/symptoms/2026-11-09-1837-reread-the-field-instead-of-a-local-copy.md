# Read the field again, not a local copy of it

Family: locals

**Symptom:** a pointer field is copied to a local, tested and used twice. The original loads the field into one
register, copies it to a second (`mov edx, eax`) for the work in between, and uses the first again at the end. Ours keeps
the copy in one register and needs another for the intermediate value, so the registers in between differ. Seen in
`CPedSaveStructure::Construct` (`5d43d0`, #219), where Android has `CEntryExit *pEE = pPed->m_pLastEntryExit;`, then
`(pEE->pLink ? pEE->pLink : pEE)->areacode` and `GetJustIndex(pEE)`.

**Try:** drop the local and read the field at each use: `CEntryExit *pLinkedEE = pPed->m_pLastEntryExit; if
(pLinkedEE->pLink) pLinkedEE = pLinkedEE->pLink; ... GetJustIndex(pPed->m_pLastEntryExit)`. An `if` instead of the
ternary, a `bool` or `uint8` temporary and a separate `pLinked = pEE` copy all left it as it was.
