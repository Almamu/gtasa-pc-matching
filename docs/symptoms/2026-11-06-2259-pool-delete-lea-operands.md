# CPool::Delete's lea has its base and index the other way round

Family: locals

**Symptom:** one byte differs in `operator delete` of `CPointRoute`, `CPatrolRoute` and `CNodeRoute`: the original has
`lea eax, [edx + ecx]`, index first, and `m_aFlags[index]` compiles to `lea eax, [ecx + edx]`. `CBuilding`'s and
`CColModel`'s `operator delete` have the same `lea`.

**Try:** nothing found yet. Bitfield flags (by a cast and as the member's own type, `uint8` or `bool`), `index[m_aFlags]`, an
unsigned parameter in `SetIsFree`, `GetJustIndex` for the local, an `if`/`else` in `SetIsFree` and setting the flag right in
`Delete` all leave it as it is. `CPool::New` for `CPointRoute` (41b5b0) matches with `Pool.h` as it stands, so its `xor`
merge of the reference bits doesn't mean the flags are bitfields.

`CColModel::AllocateData(int32, int32, int32, int32, int32, bool)` (`40f870`, #14) has the same swap in six adds, in the size
and in each `(uint8 *)m_pColData + offset`: `offset + (uint8 *)m_pColData`, `(uint32)` and `(char *)` casts, `&p[offset]`
and unsigned `size` and `offset` leave it as it is. `CColModel`'s `operator delete` was left a draft for this too.
