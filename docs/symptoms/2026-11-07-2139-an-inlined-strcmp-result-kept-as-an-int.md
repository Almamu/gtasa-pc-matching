# An inlined strcmp's result kept as an int

Family: calls

**Symptom:** an inlined `strcmp` against `""` ends in `repe cmpsb` over one byte, then materialises the result
(`je skip; sbb eax, eax; sbb eax, -1; skip: test eax, eax; je`) before branching, where `cl` folds the comparison into the
flags of `repe cmpsb` and jumps straight on them (25 bytes short). Seen in `CTaskComplexFollowPatrolRoute::CreateNextSubTask`
(`670d80`), on its anim's empty-name test, which Android writes `m_animName[0] == 0`.

**Try:** unsolved. `return strcmp(m_animName, "") == 0;`, `return !strcmp(m_animName, "");` and a `bool8` return all
gave the folded form, while Android's `m_animName[0] == 0` gives a byte test with no `repe cmpsb` at all. The draft keeps
the `strcmp` form, which at least has the original's `repe cmpsb`.
