# A complementary else-if merges identical tails

Family: flow

**Symptom:** one branch jumps into the end of the other, and the shared tail is code both branches have in Android, with no
test for the second condition: `if (Timer < m_uiFinishTime) { ...; tail } else if (Timer >= m_uiFinishTime) { ...; tail }`.

**Try:** write it as Android has it, with the tail in both and the `else if`. `cl` drops the second test as the first's
complement and merges the two tails. A plain `else` with both tails doesn't merge them (the function grows by 0x94 bytes),
and one tail after the `if`/`else` gives other registers from the first instruction on (`CCam::Process_FlyBy`, 5b25f0).
