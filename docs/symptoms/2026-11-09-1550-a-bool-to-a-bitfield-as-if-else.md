# A flag copied into a bitfield as an if/else

Family: flow

**Symptom:** `cmp [flag], 0; mov cl, [bits]; je L1; or cl, 1; jmp L2; L1: and cl, 0FEh; L2:` where `bit = flag ? true :
false` gives `setne` and a masked merge. In `CAutomobile::CAutomobile` (6b0a90) it also moved ebp's push and pop: the
whole function's register save placement changed with it.

**Try:** `if (m_sAllTaxiLights) m_nAutomobileFlags.bTaxiLight = true; else m_nAutomobileFlags.bTaxiLight = false;`
matched the whole constructor (#273).
