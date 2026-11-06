# Inline functions are only emitted where they're used

Family: classes

**Symptom:** `try-func.py` with no address doesn't list a constructor, destructor or virtual that's inline in the header, though
the issue has it under that file. In `CLodAtomicModelInfo` only `Init` compiled out of 8 functions, and the rest of the chunk
lists things like `ZN19CLodAtomicModelInfoC2Ev` and `GetModelType`. `CAEStreamTransformer`'s constructor is the same.

**Try:** leave them for the file that uses them, as `cl` emits an inline function in a file that calls it or needs the vtable. Say
so on the issue, and don't add a caller just to get it out. Function placement went by name, so those were put with the class
and not with their real file.
