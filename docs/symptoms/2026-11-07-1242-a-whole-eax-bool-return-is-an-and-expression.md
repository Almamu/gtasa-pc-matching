# A whole-eax bool return is an && expression

Family: flow

**Symptom:** a `bool` function returns `mov al, 1` on one path and `mov eax, 1` / `xor eax, eax` on another, and its last
test is `sbb al, al; inc al; test al, al; je`, where ours returns the inlined `CTaskTimer::IsOutOfTime` result straight
from `al` (`sbb al, al; inc al; ret`) and branches to a shared `xor al, al`. Seen in `CTaskSimpleStandStill::ProcessPed`
(`62f370`), whose Android source ends `if (m_bForever) return false; return m_timer.IsOutOfTime();`.

**Try:** `return !m_bForever && m_timer.IsOutOfTime();`. The `&&` is computed as an int, so its two results set all of
`eax`, while the earlier `return true` keeps `mov al, 1`. `if (m_timer.IsOutOfTime()) return true; return false;` made it
shorter still, as both `return true`s then merged.
