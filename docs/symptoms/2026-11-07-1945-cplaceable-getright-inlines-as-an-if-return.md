# CPlaceable::GetRight is an inline, written as if/return

Family: calls

**Symptom:** the original has `CPlaceable::GetRight` inlined: `mov eax, [edx + 14h]; test eax, eax; je`, the matrix's right
vector copied through `[esp + N]` and loaded, or `fld [heading]; fcos; fld [heading]; fsin; fld 0.0` kept on the FPU stack
(`CTaskGoToVehicleAndLean::CalcTargetPos`, 664770, #259). `Placeable.h` declared it out of line, as `CClouds::Render` calls its
copy at 41cc70, so ours called it. Android's `m_pMat ? m_pMat->GetRight() : m_transform.GetRight()` inlines, but builds the
heading's vector in memory and picks a pointer (a frame 12 bytes bigger).

**Try:** `if (m_pMat) return m_pMat->GetRight(); return m_transform.GetRight();` in the class. That matched, and the whole
build still matched with it, `CClouds::Render`'s call included.
