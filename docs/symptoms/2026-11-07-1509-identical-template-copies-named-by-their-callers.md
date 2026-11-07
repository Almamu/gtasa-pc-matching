# Byte-identical template copies: their callers name them, then the order

Family: tools

**Symptom:** a run of tiny placeholders that are the out-of-line copies of `std::vector` members for several element types
(`size`, `begin`, `_Ptrit::operator*`, `allocator::deallocate`, `_Destroy`...). For pointer types (`CPed *`,
`const CTask *`, `CPedAttractor *`) the copies are byte for byte the same, so a comparison can't tell which instantiation
sits where, and `try-func.py` accepts any of them. Seen in `PedAttractor.cpp` (#235), 0x5e96c0 to 0x5ecc30.

**Try:** name each copy from the calls into it first: an accepted caller's `config/aliases/` rows (#976's `insert`s name
the `_Insert_n`s), then each `_Insert_n`'s calls name that type's `_Xlen`, `_Ufill`, `_Uninit_copy`, `fill`,
`copy_backward` and so on. Only the copies nothing calls are left to the order: cl emits them in the order the source first
uses them, so line our object's sections up with the original's (a longest common subsequence over masked bytes) and keep
a pick only where a neighbour lines up too. The callers proved the plain order wrong in places: our object emits the
`_Xlen`s as `CPed *`, `CPedTaskPair`, `CPedAttractor *`, `const CTask *`, `CVector`, where the original's are `CPed *`,
`CPedTaskPair`, `const CTask *`, `CVector`, `CPedAttractor *`. Copies of `basic_string`, `char_traits` and `allocator<char>`
that our object emits came from an earlier file in the original (the `_Xlen`s call `sub_4f3f60` for the string), so leave
them out of the line-up, or they take the place of this file's copies.
