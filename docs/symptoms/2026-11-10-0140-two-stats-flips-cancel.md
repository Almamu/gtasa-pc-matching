# The two header changes that flip Stats.cpp cancel out

Family: locals

**Symptom:** the 3 bytes of `CStats::ConstructStatLine` (`55a780`, file offsets `0x15a40f`, `0x15a415`, `0x15a433`)
that `2026-11-09-2347-an-unused-inlines-body-flips-stats-cpp.md` describes differ after either of its two changes alone:
`static bool8 m_bDebugCamPCOn;` in CPad (Pad.h), or cheat.h's `IsPopulationCheatActive` written
`if (...) return true; return false;`.

**Try:** with both changes in one tree the full build ends in `matches` again (sha256 23343eaae1b8ec10...), and
`try-func.py --all` ends in `0 failed`, with `CPad::Initialise` (`541d90`, #1390) and `IsPopulationCheatActive`
(`407410`) both accepted. So landing the two together keeps the #1259 pad as it is. Seen on main at c721c16a6 plus
those two changes; any other header change before them can move the count again.
