# CEntity is 0x38 bytes, with 32 bits of flags

Family: classes

**Symptom:** a CEntity member past `pReferences` (0x24) at an offset Android's layout doesn't give, or a pad after CEntity
that starts at 0x28. Android's `CEntity::CFlags` ends in a 32-bit `bdummy`, which would push `RandomSeed` and everything
after it 4 bytes on.

**Try:** PC's flags are one 32-bit word at 0x1c. `CEntity::CEntity` (`00532a90`) stores
`RandomSeed` at 0x20, `m_nModelIndex` at 0x22, `m_pLastRenderedLink` at 0x28, `m_nScanCode` at 0x2c, `m_iplIndex` and
`m_areaCode` at 0x2e and 0x2f, `m_pLod` at 0x30, the two LOD child counts at 0x34 and 0x35 and `m_info` at 0x36, and the
dummy pool's stride is 0x38. `CPlaceable` is the vtable, `m_transform` (0x04) and `m_pMat` (0x14). `src/Game/Core/Entity.h`
has them all since #204, and subclasses' pads start at 0x38.
