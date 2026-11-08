# std::vector's code comes from the toolchain's own header

Family: tools

**Symptom:** runs of placeholders that are `std::vector` instantiations: default constructors (`mov eax, ecx` and three
zero stores at 4, 8 and 0xc), `insert(iterator, const T &)` calling a bigger `_Insert_n`, `push_back` (size against
capacity, then `_Uninit_fill_n` or `_Insert_n`/`insert`), next to a "vector<T> too long" string. `PedAttractor.cpp` (#235)
has five element types (`CPed *`, `CPedTaskPair`, `const CTask *`, `CVector`, `CPedAttractor *`), 16 bytes each: an empty
allocator, then first, last and end.

**Try:** `#include <vector>` and write `std::vector<T>`: `deps/vc7/INCLUDE/VECTOR` is the game's STL, and every
instantiation compared so far matched byte for byte, with the decorated names `try-func.py` lists
(`?push_back@?$vector@PAVCPed@@V?$allocator@PAVCPed@@@std@@@std@@QAEXABQAVCPed@@@Z`). Android's `SArray` calls map onto it:
`n()` is `size()`, `Add` is `push_back`, `Remove(i)` is `erase(begin() + i)`, and `Clear()` is `clear()`, which in this
version calls `_Tidy()` and frees the storage (`delete` first, then first, last and end zeroed). The copies come out in the
order the element types are first used in the header: the five constructors, then the five `insert`s, sat in the order
the members and statics are declared. A copy only comes out if this file uses it: the `const CTask *` and `CVector`
constructors are only used by the static initialisers of `ms_tasks` and `ms_displacements`, which have destructors and
can't be defined here (PR #548), so `5edd10` and `5edd20` stay in asm.

**Later (#235's second part):** with `ms_tasks` and `ms_displacements` defined (globals with constructors link since
`b9447f5a`), the file emits the `const CTask *` and `CVector` copies too: `5edd10` and `5edd20` matched, and so did their
`_Buy`s, allocators, `_Vector_val` constructors and the `const CTask *` destructor, which only the static initialisers and
destructors use.
