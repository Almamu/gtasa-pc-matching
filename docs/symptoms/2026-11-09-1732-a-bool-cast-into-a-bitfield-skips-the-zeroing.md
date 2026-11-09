# A bool cast into a bitfield skips the zeroing xor

Family: flow

**Symptom:** a script command setting a one-bit ped flag from a parameter comes out `xor ecx, ecx; test edx, edx; setne
cl; shl ecx, n` where the original has `test ecx, ecx; setne cl; movzx edx, cl; shl edx, n`, or a bare `setne cl` with no
zeroing when the flag is bit 0. Where the original reads the parameter with `movzx edx, byte ptr [ScriptParams + 4]` and
no `setne` at all, it truncates instead of testing.

**Try:** `pPed->m_nPedFlags.bUpperBodyDamageAnimsOnly = (bool)ScriptParams[1];` in place of Android's `!= 0`, and
`(Bool8)ScriptParams[1]` for the byte read. Matched SET_CHAR_BULLETPROOF_VEST and SET_CHAR_USES_UPPERBODY_DAMAGE_ANIMS_ONLY
in `CRunningScript::ProcessCommands2300To2399` (4762d0) and five flags of `ProcessCommands2400To2499` (478000, #61), where
TASK_SET_IGNORE_WEAPON_RANGE_FLAG's flag is the `(Bool8)` one.
