# A static initialiser leaves out its constructor's zero stores

Family: data

**Symptom:** a global's `.text$yc` initialiser does less than its constructor. `CMatrix gDummyMatrix(1.0f)` (`84e2e0`)
is only `push 1.0; mov ecx, offset gDummyMatrix; call CMatrix::SetScale`, though Android's `CMatrix(float)` sets
`m_pRwMat = NULL` and `m_owner = false` first. `CTheScripts::MissionCleanUp` (`84a720`) is `Init()`'s loop over the 75
entries with no `Count = 0`, although `CMissionCleanup()` is out of line in script.cpp (`4652b0`, calling `Init()`). A
global whose constructor only stores zeros, as `CPtrList() { m_pHead = NULL; }` does, leaves an initialiser that only
calls `atexit` (`CWorld::ms_listMovingEntityPtrs`, `84ea40`). This is what the feasibility study's 24 "`atexit`-only"
initialisers are.

**Try:** write the constructor as Android has it and define the global plainly. `cl` inlines a constructor it can see,
even one defined out of line later in the same file, into the initialiser, and drops the stores of zero, as the
object's storage is already zero. All three matched as written. Seven `atexit`-only initialisers in `849470`-`84f2ff`
(`84c1a0`, `84c4f0`, `84cc30`, `84cd60`, `84e0f0`, `84e100`, `84e6e0`) hand `atexit` a bare `ret`, so neither function
refers to any data and they have no `_$E[global]` key: they stay in asm until the tools can name them.
