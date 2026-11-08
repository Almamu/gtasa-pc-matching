# An inline callee's body lets a global stay in a register across its call

Family: calls

**Symptom:** a function that tests a global pointer, calls a small function, then reads through the pointer again keeps
it in `esi` across the call in the original, where ours reloads it from memory; or, once a local holds it, the registers
of code much further down move instead. `CStreaming::StreamZoneModels` (40a560) tests `CPopCycle::m_pCurrZoneInfo`,
calls `CCheat::IsPopulationCheatActive` (407410) and reads `m_pCurrZoneInfo->ZonePopulationType`. With
`IsPopulationCheatActive` declared only, it matched with a `pZoneInfo` local. After #1093 made it an inline in
`cheat.h` (still called, as streaming.cpp emits its out-of-line copy), that version was 4 bytes off: two slots of its
gang loop swapped (#1100).

**Try:** with the body in the file, cl knows what the callee touches, so write the global as Android does and drop the
local: `if (!CPopCycle::m_pCurrZoneInfo) return; if (CCheat::IsPopulationCheatActive()) return; if
(CPopCycle::m_pCurrZoneInfo->ZonePopulationType != ms_currentZoneType)`. That matched, and the original's `esi` reuse
shows its header had the body too.
