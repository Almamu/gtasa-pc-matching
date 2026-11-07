# An inline getter where a member read gives other registers

Family: locals

**Symptom:** a call's arguments are loaded in the original's order but into other registers: the original keeps one
object in `esi`, loads one member into `ebx` and then the other into `esi` over it, where ours loads them into `ecx` and
`ebx`. Seen in `CTaskSimpleCarGoToPointNearDoorUntilDoorNotInUse::Clone` (`646ec0`, #255), which reads
`m_pTaskWaitForDoor->m_iTargetDoor` in Android. Reading the other member directly as well made it worse.

**Try:** an inline getter for the member. Android declares `int GetTargetDoor() const;` without a body; giving it
`{ return m_iTargetDoor; }` and calling it matched.
