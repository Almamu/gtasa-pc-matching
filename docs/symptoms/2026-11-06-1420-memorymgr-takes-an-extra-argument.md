# CMemoryMgr's Malloc and Realloc take an extra argument

Family: game

**Symptom:** a call to `CMemoryMgr::Malloc` or `Realloc` written from Android's source pushes one argument fewer than the
original. `FxMemoryPool_c::Init` pushes `0` and then the size before `call _ZN10CMemoryMgr6MallocEj`, and `Optimise` pushes
`0`, the size and the pointer before `Realloc`. Android declares `Malloc(size_t)` and `Realloc(void *, size_t)`, and the asm
labels carry those one-argument names. Neither function here reads the extra argument (`72f420` and `72f440` only pass
`[esp+4]`, and `[esp+4]`/`[esp+8]`, on to `malloc`/`realloc`), and of the 73 calls to `Malloc` in `asm/text`, 54 push an
immediate `0` for it and the rest a register.

**Try:** declare the extra argument, with no name, as `src/Game/RwStuff/MemoryMgr.h` does (`Malloc(size_t size, uint32)`),
and pass `0`. Its type and name are unknown, so `uint32` is a guess that only has to be 4 bytes. `Free` takes one argument
as on Android.
