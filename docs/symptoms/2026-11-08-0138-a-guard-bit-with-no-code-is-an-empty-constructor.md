# A static's guard bit with no code is an empty constructor

Family: data

**Symptom:** a function opens with a run of `test al, N / jne / or eax, N / mov [guard], eax` for its function-local
statics where some bits do nothing else: no constructor call, no store, no `atexit`. `CCollision::ProcessColModels`
(`4185c0`) sets bits 1, 2 and 4 that way before the two `CMatrix` statics' bits 8 and 0x10 (which clear `m_pRwMat` and
`m_owner` and register their destructors). Its statics are Android's `aSpheresA[128]`, `aSpheresB[128]` (`CColSphere`)
and `aLinesA[16]` (`CColLine`), and with Android's `CColSphere`, which has no constructor, cl gives the sphere arrays no
bit, so every later bit is wrong.

**Try:** give the class an empty inline constructor (`CColSphere() {}` in `src/Game/Collision/ColSphere.h`, as `CColLine`
has on Android). Each array of it then takes a bit and its constructor loop is optimised away, as in the original. The
full build still matched with it.
