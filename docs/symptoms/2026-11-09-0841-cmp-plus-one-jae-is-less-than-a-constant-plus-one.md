# `cmp cx, 3Dh; jae` for a counter `<= 60`

Family: flow

**Symptom:** the original tests `m_nSuspensionHydraulics <= ACTIVE_COUNTER` (60) with `cmp cx, 3Dh; jae`, yours with
`cmp cx, 3Ch; ja`. `CAutomobile::HydraulicControl` (`6a07a0`, #273).

**Try:** `m_nSuspensionHydraulics < ACTIVE_COUNTER + 1`: cl keeps the bound it's given. Plain `<=` with a cast, or
`ACTIVE_COUNTER >= m_nSuspensionHydraulics`, give `3Ch; ja`.
