# A duplicated tail with its own epilogue

Family: flow

**Symptom:** both arms of an if end with the same stores and each has its own epilogue and `ret`, and a callee-saved
register is pushed inside one arm only. Android's source shares the stores after the if, and that gives one copy reached
by a `jmp`. Seen in `CDecisionMakerTypes::RemoveDecisionMaker` (`6043a0`).

**Try:** write the stores in each arm. `if (!m_bIsActive[i]) return;` with the shared tail, and `!m_types[i]` for
`m_types[i] == 0`, didn't change it.
