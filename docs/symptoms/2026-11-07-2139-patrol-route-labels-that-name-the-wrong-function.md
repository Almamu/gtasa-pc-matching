# Labels in TaskGoTo that name the wrong function

Family: tools

**Symptom:** `try-func.py` reports a name mismatch on a call, or a label's name doesn't fit what the function does.
`66d4b0` is labelled `_ZN29CTaskComplexFollowPatrolRoute8SetRouteERK12CPatrolRouteffb`, but it takes one argument
(`ret 4`) and copies a route's points and anim names: it's `CPatrolRoute::From`, and `CTaskComplexFollowPatrolRoute::SetRoute`
is `sub_672bd0`. `460c80`, labelled `_ZN18CTaskComplexWanderC2Eih`, is `CTaskComplexWanderCop`'s constructor (it stores
`_ZTV21CTaskComplexWanderCop`).

**Try:** check a label's name against the body (argument count, vtable stores) before trusting it. `66d4b0`'s was renamed to
`_ZN12CPatrolRoute4FromERKS_` across `asm/` (#52, part 4). `460c80`'s stays, as its function stays in asm.

`5e7ec0`, labelled `CPed__RemoveFromTurretMode`, is `CPed::DettachPedFromEntity`: it saves and clears `m_pAttachToEntity`
(`0xfc`) first and tests for `PED_DIE`, as Android's does, and the seek task's `ControlSubTask` calls it where Android calls
`DettachPedFromEntity`. Renamed to `_ZN4CPed20DettachPedFromEntityEv` across `asm/` (#52, part 5). Name-like vtable labels
such as `CTaskSimpleSlideToCoord__clone` and `__getId` fail the name check too: renamed to their Itanium names.
