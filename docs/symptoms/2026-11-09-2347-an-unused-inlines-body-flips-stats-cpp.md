# An unused inline's body in a header flips Stats.cpp

Family: locals

**Symptom:** a change to a header that Stats.cpp includes makes the full build differ in 3 bytes at file offsets
`0x15a40f`, `0x15a415` and `0x15a433`, in `CStats::ConstructStatLine` (`55a780`), though the change is to nothing
Stats.cpp uses. Two seen: declaring `static bool8 m_bDebugCamPCOn;` in CPad (Pad.h), and rewriting cheat.h's inline
`CCheat::IsPopulationCheatActive` from `return a || b || ...;` to `if (a || b || ...) return true; return false;`. Stats.cpp
never calls `IsPopulationCheatActive`, so the statements of an inline body count too, not only declarations.

**Try:** nothing in Stats.cpp may change for it (#1259's pad is the maintainer's to re-tune), so leave the function in asm
and say on its issue which header change it needs. Both functions compare clean on their own: `CPad::Initialise`
(`541d90`) and streaming.cpp's copy of `IsPopulationCheatActive` (`407410`), whose `mov al, 1` / `xor al, al` only the
`if` form gives.
