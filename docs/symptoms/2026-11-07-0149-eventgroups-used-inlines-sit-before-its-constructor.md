# EventGroup.cpp's used inlines sit before its constructor

Family: game

**Symptom:** three unreferenced placeholders, filed under `fxUtils.cpp` (#85), sit right before `CEventGroup::CEventGroup`
(`4ab340`): `sub_4AB310` (`mov al, [esp + 4]; mov [ecx + 8], al; ret 4`), `sub_4AB320` (`inc dword ptr [ecx + 4]; ret`)
and `sub_4AB330` (`mov al, [ecx + 0x25]; shr al, 4; and al, 1; ret`).

**Try:** they're `CEvent::ForcePersistence`, `CEvent::Tick` and `CEventDamage::GetIsStealthMode`, the inlines
`EventGroup.cpp` uses (`Add` and `TickEvents`): `try-func.py src/Game/Event/EventGroup.cpp` lists
`?ForcePersistence@CEvent@@QAEX_N@Z`, `?Tick@CEvent@@QAEXXZ` and `?GetIsStealthMode@CEventDamage@@QBE_NXZ` among what it
compiled, with Android's `Events.h` bodies, and `CEventDamage`'s `m_bStealthMode` is bit 4 of the byte at `0x25` here. They
were left in asm for #85's open PR to decide. Likewise `sub_4ABB40` to `sub_4ABC20` after `EventGroup.cpp` (`fldlg2; fyl2x`
twice, `lea eax, [ecx + 0x10]`, `mov ax, [ecx + 0x22]`, CPed flag setters at `0x46c`, `fld [ecx + 0x540]`) are the next
file's, `Events.cpp`'s, and `sub_4abac0` before them is `CEventSource::ComputeEventSourceType` from `EventSources.cpp`: its
callers are `CEventEditableResponse::ComputeResponseTaskType` and `ComputeResponseTaskOfType`, as in Android.
