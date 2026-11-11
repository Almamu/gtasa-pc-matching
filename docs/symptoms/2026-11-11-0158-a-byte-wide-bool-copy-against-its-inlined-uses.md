# A byte-wide bool in an inline's copy that its inlined uses don't allow

Family: calls

**Symptom:** an inline's out-of-line copy ends `neg al; sbb al, al; inc al` where yours ends `neg al; sbb eax, eax;
inc eax`. `CEntity::TreatAsPlayerForCollisions` (copy at 541f70, called from Automobile.cpp) is
`mov al, [ecx + 0x36]; and al, 0xf8` and then that, where Entity.h's `return m_info.nStatus == STATUS_PLAYER;` gives the
32-bit form.

**Try:** `return m_info.nStatus == STATUS_PLAYER ? true : false;` and an `if` returning `true` and `false` both give the
original's copy, compiled in Automobile.cpp and in Physical.cpp. But `CPhysical::ProcessCollisionSectorList` (54ba60,
matching) inlines it, and comes out 580 bytes off with either form, and right only with the `==`. So the copy and the
inlined uses don't come from one body yet; the copy stays in asm. Run the whole build after changing an inline in a shared
header: `try-func.py` compared the copy clean while the build no longer matched.
