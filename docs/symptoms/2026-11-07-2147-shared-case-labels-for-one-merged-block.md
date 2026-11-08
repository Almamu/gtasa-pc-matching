# Two cases with one body can need shared labels

Family: flow

**Symptom:** the original has one block for two case values (both compares jump to the same address), placed after the
other cases, and ours has two copies of the body, one placed among the earlier cases, so the function is longer and every
case after it moves. Seen in `CTaskComplexEnterCarAsPassengerWait::CreateNextSubTask` (`643e10`, #31), where Android writes
`TASK_SIMPLE_WAIT_UNTIL_PED_IN_CAR` and `TASK_COMPLEX_SEQUENCE` as two cases with the same `if (m_pTargetVehicle) ... else
...` body: 0x136 bytes against the original's 0xf0.

**Try:** write the two values as one group of labels (`case A: case B:`) over a single body. It matched at once. This is the
other direction of `2026-11-07-1804-identical-case-bodies-keep-their-own-epilogues.md`, where separate cases were needed:
cl doesn't merge identical case bodies itself here, so the number of blocks in the original says how the labels were
grouped.
