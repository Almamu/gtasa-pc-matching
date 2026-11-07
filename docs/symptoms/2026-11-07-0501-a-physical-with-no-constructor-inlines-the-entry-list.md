# A class with no declared constructor stores a member's zero in each subclass

Family: classes

**Symptom:** an extra `mov dword ptr [esi + 0B0h], 0` after the base constructor's call in every `CObject` constructor, and the
call itself goes to the wrong base. `CPhysical` had a virtual destructor but no declared constructor, so `cl` wrote an implicit
one inline in each subclass: `CEntity()`, then `m_listEntryInfo`'s constructor.

**Try:** declare the constructor (`CPhysical();`). All three of `CObject`'s and `CObject::Create` then matched.
