# A case that does what the default does

Family: flow

**Symptom:** a switch's compare chain has a `sub eax, N` with no jump after it, falling straight into the default's code
(`sub eax, 0190h; je case400; sub eax, 015h` then the `return NULL`). Without the case, `cl` leaves the `sub` out and the
chain's other constants change. Seen in `CTaskComplexInvestigateDisturbance::CreateNextSubTask` (`6749f0`), where 400 + 0x15
is `TASK_SIMPLE_SCRATCH_HEAD`, which Android's switch doesn't have.

**Try:** add the case with the default's body (`case CTaskTypes::TASK_SIMPLE_SCRATCH_HEAD: return NULL;`). It matched, with
each case returning its task directly rather than through Android's `p` local, which put an extra `xor edi, edi` up front.
