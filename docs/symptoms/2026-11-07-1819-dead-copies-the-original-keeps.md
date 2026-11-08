# Dead copies the original keeps

Family: locals

**Symptom:** the original copies a position into a stack `CVector` and a zero-extended model index into a dead argument
slot, and never reads either, where cl drops every copy and the function comes out less than half the size.
`CWorld::TestForBuildingsOnTopOfEachOther(CPtrList &)` (`563950`, Android's comment: "the comparison is compiled out")
stores each entity's position, both loops' into the same 12-byte slot, and `(uint32)m_nModelIndex` once per outer
entity with a non-empty rest of the list. Android's body gives `0x2e` bytes against `0x80`.

**Try:** nothing found yet. An empty `if (posn == posn2 && ...) {}`, a `sprintf` in the `if`, and a squared distance
instead of `==` all compile to nothing or to something far bigger. Left a draft.
