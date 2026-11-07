# A callee earlier in the file changes what survives a call

Family: calls

**Symptom:** `CConversations::RemoveConversationForPed` keeps its loop pointer in `edx` across `call sub_43a710`, though `edx` is a scratch register, and ours moves
everything up by a register (`ebp`, `esi`), with an extra `push`. The inlined `Clear` was right.

**Try:** define the callee before the caller in the same file. `CConversationNode::ClearRecursively` (`43a710`, listed under cheat.cpp as it precedes `conversations.cpp` in the binary) has `ecx`, `eax`
and `esi` only, so cl knows `edx` survives it. With its body in the file, `RemoveConversationForPed` matched without any other change. So a mismatch that's only about a
scratch register held across a call means the callee is defined in the same source file, and the file's first functions may be listed under the unit before it.
