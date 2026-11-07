# A float kept in `st(0)` across a branch can be a second local

Family: floats

**Symptom:** `mov eax, [esi + 0x14]; mov [esp + 8], eax`, a copy to the stack, where the original has `fld [esi + 0x14]` and
stays on the x87 stack through `jne` and `fmul`, in `CWanted::ReportCrimeNow`. Android has one `Multiplier` for all of it.

**Try:** give the first part a local of its own, and start the variable that's stored from the clamp:
`float BaseMultiplier = m_fMultiplier; if (...) BaseMultiplier *= 0.3f; float Multiplier = CMaths::Max(0.0f, BaseMultiplier);`.
