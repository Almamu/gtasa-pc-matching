# new[] of a plain type calls the scalar operator new

Family: calls

**Symptom:** the asm calls `_Znwj` and `_ZdlPv` (scalar `operator new` and `delete`), though the binary has `_Znaj` and
`_ZdaPv` too, and Android's source has `new uint16[NUM_MODEL_INFO_IDS]` and `delete[]`, as in
`CModelInfoAccelerator::AllocModelInfoIds` and `FreeModelInfoIds`.

**Try:** keep Android's `new T[n]` and `delete[]`. On a type with no destructor this `cl` calls `??2@YAPAXI@Z` and
`??3@YAXPAX@Z`, which `try-func.py` sent to `_Znwj` and `_ZdlPv`, and both functions matched as written. Don't reach for
`operator new(size)` to get the scalar call.
