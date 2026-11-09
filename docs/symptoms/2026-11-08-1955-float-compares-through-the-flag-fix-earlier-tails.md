# Float compares set through LatestCmpFlagResult fix tails in earlier cases

Family: flow

**Symptom:** in a `ProcessCommands` switch, cases near the top (`*p += ScriptParams[0]` in ADD_VAL_TO_INT_VAR) don't
jump to an earlier case's `mov [edi], eax` and epilogue as the original's do, and the function comes out smaller; much
later, the original's float compares store `mov byte ptr [esp + N], 1; je; mov byte ptr [esp + N], 0` and push the slot,
where Android's `UpdateCompareFlag(*(float *)p > x)` pushes a register.

**Try:** write only the float compares as `if (...) LatestCmpFlagResult = TRUE; else LatestCmpFlagResult = FALSE;
UpdateCompareFlag(LatestCmpFlagResult);` and keep the int compares direct. In `CRunningScript::ProcessCommands0To99`
(465e60, #57) that alone put the early cases' tails and the size (0xf80) right: nothing in those cases had changed, so a
difference in one case can show up as tail merging anywhere in the switch.
