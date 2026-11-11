# VC6 reloads a file-static global after stores through a pointer, and inlines what cl 13 needed `__forceinline` for

Family: data

**Symptom:** code written for cl 13 has a file static made external, or a plain function made `__forceinline`, in a
RenderWare file. In `bamemory.c` (#497), `_masterFreeListPtr` was external because cl 13 kept a static whose address is
never taken in a register across the stores of `rwLinkListRemoveLLLink`, and `RwFreeListDestroy` was `__forceinline` so
`_rwMemoryClose` (8020f0) would inline it twice.

**Try:** once the file is built with VC6, put Android's form back. With `static RwFreeList *_masterFreeListPtr;`, no
`__forceinline` anywhere in the file (also `_RwFreeListFree`, `FreeListBlockIsEmpty`, `_rwFreeListModuleOpen` and
`_rwFreeListModuleClose`), every matched function of `bamemory.c` matched under VC6. The static needs its alias renamed
to the `__local_src_..._masterFreeListPtr` form. `FreeListCreate` has to stay external only because it's a draft, so its
definition isn't in the matching build.
