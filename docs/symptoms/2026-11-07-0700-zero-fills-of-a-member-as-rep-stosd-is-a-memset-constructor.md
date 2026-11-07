# `rep stosd` of a member in a constructor is its own constructor's memset

Family: classes

**Symptom:** right after the vtable store, `xor eax, eax; lea edi, [esi + 0x5e0]; mov ecx, 6; rep stosd` in `CBoat::CBoat`, for the
0x18 bytes of `CDoor BoatDoor`, with nothing like it in Android's source for the constructor.

**Try:** `CDoor() { memset(this, 0, sizeof(CDoor)); }`. A constructor that sets each member to 0 doesn't give it.
