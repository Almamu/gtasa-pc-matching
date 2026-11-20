# cl can need a dead store that r15c drops without a trace, and such a store is unbacked

Family: locals

**Symptom:** a form that fits libGTASA's rows is a few bytes off under cl (registers swapped, a `xor eax, eax` of the
original's missing). The only form that gives cl's bytes adds a store of a value the local already holds.

**Try:** measure it, but don't land it untagged. The store is dead, so r15c removes it before it leaves anything:
there's no row, no location-list entry and no code to compare. Contrast
[11-20-0048](2026-11-20-0048-a-dead-store-in-a-location-list-is-a-symbol-cl-counts.md), where libGTASA's location
list does show the store. `CTaskComplexFollowPatrolRoute::CreateSubTask` (670b00, epi3 #3571) has its epilogue at
6357:5, and the DWARF has one `p`. Android's `if (m_pRoute->GetSize() != 0) { ... } break;` is 11 bytes off under cl:
the size ends up in ecx/eax the other way round, and the original's NULL path has its own `xor eax, eax`. This gives
cl's bytes:

```cpp
CTask *p = NULL;
...
if (m_pRoute->GetSize() == 0)
    p = NULL;       // dead: p is already NULL
else
{
    ...
}
```

r15c gives the same code and rows with the `p = NULL;` arm and without it, so nothing in libGTASA backs it. Landing it would
need a FAKEMATCH tag, so epi3 left ours and listed the function on #3403.
