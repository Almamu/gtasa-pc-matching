# A member stored and loaded back as a conversion's temporary

Family: order

**Symptom:** the original stores a constant into a `uint32` member, then `fild`s the member (with the usual `jge` / `fadd
2^32` for an unsigned value), multiplies, `__ftol2`s into the member again and adds the time to it, where Android's one
expression `m_nNextAttackTime = (uint32)(fMult * DEFAULT_FIGHT_ATTACK_PERIOD) + CTimer::GetTimeInMilliseconds();` loads the
global itself. Seen in `CTaskSimpleFightingControl::ProcessPed` (`62a0a0`, #254).

**Try:** three statements on the member, as `CTaskSimpleGunControl::ProcessPed` has them in Android:
`m_nNextAttackTime = DEFAULT_FIGHT_ATTACK_PERIOD; m_nNextAttackTime *= fAttackTimeMult; m_nNextAttackTime +=
CTimer::GetTimeInMilliseconds();` matched.
