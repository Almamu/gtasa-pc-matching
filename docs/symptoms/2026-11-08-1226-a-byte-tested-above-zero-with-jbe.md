# A byte tested above zero with `jbe`

Family: flow

**Symptom:** `mov al, byte ptr [ecx + 20h]; test al, al; jbe skip`, where `if (byte != 0)` gives `je`, or `cmp al, bl; je`
with a zero register.

**Try:** `> 0` on the unsigned byte. `CObject::ObjectDamage` (`5a0d90`) tests `m_pObjectInfo->m_fxMode > 0`.
