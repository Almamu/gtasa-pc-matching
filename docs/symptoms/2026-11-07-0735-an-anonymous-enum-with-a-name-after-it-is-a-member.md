# An anonymous enum with a name after it is a member

Family: classes

**Symptom:** every member of a class sits 4 or 8 bytes after a gap that nothing reads, as `m_pPed` at 0x10 in
`CTaskComplexBeInCouple`, whose base ends at 0xc, and `m_idString` at 0x14 in `CTaskComplexPartner`.

**Try:** look for `enum { ... } PartnerType_e;` in Android's header. With no `typedef`, that declares a 4-byte member of an
anonymous enum, and `CTaskComplexPartner` has two of them. Copy them as they are rather than padding by hand.
