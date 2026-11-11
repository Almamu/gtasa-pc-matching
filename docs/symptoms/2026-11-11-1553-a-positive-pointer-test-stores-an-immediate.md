# `if (p == NULL) x = 0;` stores the tested register; the positive test stores the immediate

Family: flow

**Symptom:** several `m_nSwimState = SWIM_IDLE` stores (0) that the original sends to one shared `mov word ptr [edi +
0Ah], 0` come out as `mov word ptr [edi + 0Ah], ax` right after each `test eax, eax; je` (cl knows the pointer it just
tested is 0), so they can't merge and the function is 0x18 bytes long. `CTaskSimpleSwim::ProcessSwimAnims` (6899f0, #264),
with Android's `pAnim = RpAnimBlendClumpGetAssociation(...); if (pAnim == NULL) m_nSwimState = SWIM_IDLE; else ...`.

**Try:** test the pointer the other way round and put the store in the `else`: `if (pAnim) { ... } else m_nSwimState =
SWIM_IDLE;`. Each such store became the immediate form, they all merged into the one the original has, and the function
matched. A goto to one shared store had merged them too, but in the wrong place.
