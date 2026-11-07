# CPool's flag reads have base and index the other way round in a few pools

Family: locals

**Symptom:** one byte differs in a read of `m_aFlags[index]`, in the SIB byte only. `CPool<CStuntJump>::GetSlot` has
`cmp byte ptr [edx + eax], 0` where `CPool<CTask>::GetSlot` has `[eax + edx]`, with the same registers loaded the same way,
and `Pool.h` gives the second. `CPool::New` shows how far it goes: 42 pools have `test byte ptr [esi + edi], 80h`, and 6 have
`[edi + esi]`, among them `CIplFile`, `CCollisionFile`, `CEntryExit` and `CStuntJump`.

**Try:** nothing found yet. `/Zi`, `/Ot`, `/Og`, `/Oi-`, `/G6`, `/G7`, `/Ox`, `/GS` and `/Gs` leave it as it is, and so does the
order of the functions in the file and including `<new>`. The stunt jump pool's constructor, `GetSlot`, `Empty` and `New` stay
in asm for this. See also [pool-delete-lea-operands](2026-11-06-2259-pool-delete-lea-operands.md).
