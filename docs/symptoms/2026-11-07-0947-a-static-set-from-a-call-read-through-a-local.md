# A static set from a call, read through a local

Family: locals

**Symptom:** a function stores a call's result in a static pointer and then reads through it in a loop. The original keeps
the result in a register (`mov edi, eax; push edi; mov [static], edi`) and reads `[edi + n]` in the loop, where code that
uses the static throughout reloads it (`mov eax, [static]`), takes other registers and comes out longer.
`CGangWars::StartOffensiveGangWar` (`446050`) was 0x3c1 bytes against 0x3b0.

**Try:** a local for the result, with the static assigned from it and the loop reading the local:
`CZoneInfo *pZoneInfo = CTheZones::GetZoneInfo(...); pZoneInfoToFightOver = pZoneInfo;`. The stores after the loop
still go through the static, as in the original. It matched.
