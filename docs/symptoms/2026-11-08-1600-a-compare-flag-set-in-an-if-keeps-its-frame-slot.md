# A compare flag set in an if keeps its frame slot

Family: locals

**Symptom:** a script switch's compare-flag cases go through a byte slot in the original (`and dl, 1; mov byte ptr
[esp + 0x18], dl; mov eax, dword ptr [esp + 0x18]; push eax`, or `mov byte ptr [esp + 0x18], 0; je; mov byte ptr
[esp + 0x18], 1`), where ours keeps the value in a register (`and edx, 0xffffff01; push edx`, `xor ecx, ecx; mov cl, [x]`),
and every other local of the function sits one slot off (0x434 bytes of frame against 0x438).

**Try:** set `LatestCmpFlagResult` with an `if` and pass that: `if (pPed->m_nPedFlags.bIsDucking) LatestCmpFlagResult =
TRUE; else LatestCmpFlagResult = FALSE; UpdateCompareFlag(LatestCmpFlagResult);`, and `LatestCmpFlagResult = FALSE; if
(x) LatestCmpFlagResult = TRUE;` where the original stores 0 first. A plain assignment, `!= 0`, `? TRUE : FALSE` or a
`bool` local all kept the register. In `CRunningScript::ProcessCommands1400To1499` (48eaa0, #69) the if forms in 1431,
1440, 1443 and 1453/1454 gave the original's slot to the flag and with it the whole frame; 1453 and 1454 then share 1443's
tail as the original's do. 1445 (DO_2D_RECTANGLES_COLLIDE) is `LatestCmpFlagResult = TRUE;` and four `if (top1 <
bottom2) LatestCmpFlagResult = FALSE;`, not Android's `&` of the four compares.
