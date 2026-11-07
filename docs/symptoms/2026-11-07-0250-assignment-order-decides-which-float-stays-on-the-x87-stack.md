# The order of two float assignments decides which local stays on the x87 stack

Family: floats

**Symptom:** a float local lives in a frame slot (`push ecx` in the prologue, `fld [esp + N]` at each use, and an integer
`mov eax, [esp + a]; mov [esp + N], eax` where it's assigned), where the original keeps it on the x87 stack all through
the function, with `fld st(1)` at its uses and `fstp st(0); fld [timeThis]` where it's assigned. Seen in
`FxInterpInfoFloat_c::GetVal(int, float, float)` (`sub_4a85c0`), with `time1`, `val1` and `count` all on the x87 stack
in the original: 484 bytes differed, 0x21a against 0x210. Declaration order changed nothing (all 24 orders tried).

**Try:** swap the assignments: `time1 = timeThis; val1 = m_keys[attribId][i];` where Android has `val1` first. The
value pushed first is the one deeper on the stack, and with `time1` assigned first the frame went away and the function
came to the original's size, 47 bytes from matching.
