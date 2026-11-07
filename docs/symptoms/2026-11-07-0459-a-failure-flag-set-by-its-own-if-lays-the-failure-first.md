# A failure flag set by its own if lays the failure first

Family: flow

**Symptom:** a bool local that starts `false` is kept on the stack (`mov byte ptr [esp + N], bl` early, read back once), and
the failure block (`CloseFile` and `return false`) comes right after the tests, with the success at the end. With `if (size
< 4 || bFailed) { CloseFile(); return false; }` the failure went to the end in `CheckDataNotCorrupt` (`5d1170`, #220), and
`bFailed` was folded into a register.

**Try:** set the flag in a separate `if` and test it alone: `if (PcSaveHelper.GetErrorCode() != 0) bFailed = true; if
(ms_WorkBufferSize < 4) bFailed = true; if (bFailed) { CloseFile(); return false; }`. The function's last `return a == b;`
then needed `if (a == b) return true; return false;` for a `sete al` with no `xor eax, eax`, as in
`2026-11-06-1449-a-returned-bool-comparison-goes-through-cl.md`.
