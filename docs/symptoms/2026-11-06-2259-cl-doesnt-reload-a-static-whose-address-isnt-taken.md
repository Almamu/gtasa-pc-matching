# cl doesn't reload a static global whose address is never taken

Family: data

**Symptom:** a RenderWare function stores through a pointer read from a global and then reads the global again, and the
original loads it from memory a second time (`mov eax, dword ptr [_masterFreeListPtr]` between the two stores of
`rwLinkListRemoveLLLink(&_masterFreeListPtr->link)`) where `cl` 13 keeps it in a register. `cl` knows a `static` global
whose address is never taken can't change through a pointer. Seen in `_rwMemoryOpen` and `_rwMemoryClose` (`bamemory.c`,
#366); the SDK's `bamemory.obj` (48 build 9044) has `_masterFreeListPtr` static (storage class 3) and the game's bytes.
In `_rwMemoryClose` it also moved the load before a flag test that the original does first.

**Try:** declare the global external: both functions then matched byte for byte. It's a FAKEMATCH when the original's is
`static` (#497).
