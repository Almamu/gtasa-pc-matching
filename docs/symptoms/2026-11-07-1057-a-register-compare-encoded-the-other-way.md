# A register-to-register compare encoded the other way round

Family: tools

**Symptom:** the same instructions and registers as the original's, but one `cmp al, bl` is `38 d8` (the `cmp r/m8, r8`
form) in the original where `cl` writes `3a c3` (`cmp r8, r/m8`), so the bytes differ with the disassembly the same.
`CTheScripts::AddScriptSearchLight` (493000) has it in its slot search; its neighbour `AddScriptEffectSystem` (492f90) has
the 3-byte `lea esp, [esp]` loop padding against `cl`'s 4-byte `8d 64 24 00`, the copy protection's other rewrite.

**Try:** nothing in the source picks the opcode direction: it's another of the forms `cl` never emits, so the function is a
draft that differs only there. Compare the disassembly as well as the byte count before spending tries on it.
