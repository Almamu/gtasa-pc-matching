# An IsSet test before a call of IsOutOfTime

Family: calls

**Symptom:** the original tests a timer's `m_bIsActive` inline (`test al, al; je`) and then calls `CTaskTimer::IsOutOfTime`
out of line (`lea ecx, [esi + 34h]; call 420e30`), though that copy tests `m_bIsActive` again, while the rest of the file
inlines `IsOutOfTime` whole. Thirteen functions in `asm/` call 420e30, six of them right after such a test.
`CTaskComplexSmartFleePoint::ControlSubTask` (65c1e0, #258) has Android's `else if (m_timer.IsOutOfTime())`, which `cl`
inlines.

**Try:** `else if (m_timer.IsSet() && m_timer.IsOutOfTime())`. `cl` then calls `IsOutOfTime` instead of inlining it, as
the original does, and the function went from 274 bytes differing to 76. It's still a draft for its registers.
