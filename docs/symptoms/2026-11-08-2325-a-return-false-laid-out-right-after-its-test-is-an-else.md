# A failure return laid out right after its test is an else

Family: flow

**Symptom:** the original tests `m_eState` against 0 and 1 with `je` to the rest of the function. The `return false`
epilogue comes right after the second test, and later tests jump back up to it. Android's
`if (m_eState != READY && m_eState != FIRING) return false;` gives `jne` to an epilogue placed after the code that
follows, and so did `!(a || b)` and folding the later tests into one condition.

**Try:** put the code that follows in the then-block and the return in an `else`:
`if (m_eState == READY || m_eState == FIRING) { ...ammo checks... } else return false;`. That matched
`CWeapon::Fire` (`742300`, #39).
