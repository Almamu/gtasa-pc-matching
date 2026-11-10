# Two returns become one tail call through the argument slot

Family: flow

**Symptom:** the original stores one of two constants straight into its own unused argument slot (`mov dword ptr [esp + 4], 0386h`, then on the other path `mov dword ptr [esp + 4], 01F7h`) and tail-jumps to the callee. Cl puts the choice in a register first. Seen in `CTaskComplexEvasiveDiveAndGetUp::CreateFirstSubTask` (`6560a0`, #257), written `int iSubTaskType = ...; if (!m_bAchieveHeadingFirst) iSubTaskType = ...; return CreateSubTask(iSubTaskType);`.

**Try:** a return in each branch, `if (m_bAchieveHeadingFirst) return CreateSubTask(A); return CreateSubTask(B);`. The two tail calls merge with the argument stored in place. A conditional expression in the call, and the variable set in an if/else, both left the register.
