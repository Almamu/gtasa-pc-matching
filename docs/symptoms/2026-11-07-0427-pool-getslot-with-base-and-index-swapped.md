# CPool::GetSlot with base and index swapped

Family: locals

**Symptom:** one byte differs in functions of src/Game/Collision/ColStore.cpp: `cmp byte ptr [eax + edx], 0` where the original has `[edx + eax]`, in the SIB byte, with the flags in edx and the index in eax, as in CColStore::AddRef at 4107a0.

**Try:** nothing found yet. `index[m_aFlags]` makes no difference, and a test of the sign instead of `& 0x80` is wrong: the same chunk's HasCollisionLoaded has `test byte ptr [edx + ecx], 0x80`. Six functions of the chunk stay out for this byte alone.
