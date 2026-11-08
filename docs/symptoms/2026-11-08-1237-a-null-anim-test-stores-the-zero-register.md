# A store after a NULL test uses the register just found to be 0

Family: flow

**Symptom:** every `m_nSwimState = SWIM_IDLE;` after `if (pAnim == NULL)` comes out as `mov word ptr [edi + 0Ah], ax`
(the anim's register, known to be 0) right after the test, where the original sends all six of them (the jump, climb,
dive, breast and crawl cases, and the climb's water test) to one shared `mov word ptr [edi + 0Ah], 0` with `je`. Nothing
merges, and the function is 0x18 bytes longer. `CTaskSimpleSwim::ProcessSwimAnims` (`6899f0`, #264).

**Try:** nothing found yet. Routing them all to one store with a `goto` merges them, but cl then places the target
elsewhere. It's a draft.
