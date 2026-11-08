# A task timer's flag tested twice in a row

Family: flow

**Symptom:** after setting a `CTaskTimer` when it isn't set, the original loads `m_bIsActive` again and tests it twice,
`mov al, [esi + 0x30]; test al, al; je out; test al, al; je out`, before `IsOutOfTime`'s stopped check, while the jump from
the already-set path goes straight past both tests. Android's `if (m_forceMakeCarTimer.IsOutOfTime())` gives a single test,
and the function is 0xb bytes short (`CTaskComplexGoToPointAnyMeans::ControlSubTask`, `672a50`).

**Try:** `if (m_forceMakeCarTimer.IsSet() && m_forceMakeCarTimer.IsOutOfTime())`: cl keeps `IsOutOfTime`'s own test of the
flag after `IsSet`'s, and threads the jump from the path that knows it's set past both. It matched as written.
