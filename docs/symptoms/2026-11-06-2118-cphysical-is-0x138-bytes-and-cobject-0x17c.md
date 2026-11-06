# CPhysical is 0x138 bytes, and CObject 0x17c

Family: classes

**Symptom:** a CPhysical or CObject member, or a subclass's pad, at an offset Android's layout doesn't give.

**Try:** PC's CPhysical has Android's members in Android's order, each at its natural 32-bit offset from 0x38:
`CPhysical::CPhysical` (`00542260`) stores `m_fPrevDistFromCam` (100.0) at 0x38, the flags (`bDoGravity`) at 0x40, the six
vectors from 0x44 to 0x8b, `m_fMass`, `m_fTurnMass` and `m_fMassMultiplier` (1.0) at 0x8c to 0x94, `m_fAirResistance` at
0x98, `m_vecCOM` at 0xa4, `m_listEntryInfo` at 0xb0, the six collision records from 0xbc (`rep stosd`, `ecx` 6),
`m_nDamagedPieceType` at 0xf8, `m_AttachQuat` at 0x118, `m_lightingFromCollision` (1.0) at 0x12c and `m_pRealTimeShadow`
at 0x134, its last. CObject's own members start at 0x138 (`m_pControlListNode`, `ObjectCreatedBy` at 0x13c, both in
`CObject::Init`), and `CCutsceneObject::CCutsceneObject` (`005b19d0`) starts its own at 0x17c. `src/Game/Core/Physical.h`
has CPhysical's members since #208, and subclasses' pads start at 0x138 (CObject's at 0x17c).
