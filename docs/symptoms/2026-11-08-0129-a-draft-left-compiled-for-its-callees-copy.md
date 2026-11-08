# A draft left compiled for its callee's copy

Family: tools

**Symptom:** an out-of-line copy of an inline member (`CTaskComplexSeekEntity<CEntitySeekPosCalculatorFixedPos>::ComputeSeekPos`,
`673ba0`) is only called from a function that doesn't match yet (the instance's `ControlSubTask`, `673540`). With the caller
under `#ifdef NONMATCHING`, every other use inlines it and the matching build has no symbol to accept.

**Try:** leave the caller outside the `#ifdef` and record it with `--draft` all the same, with a comment saying why. The
matching build doesn't link it, the copy compiles and matched, and `build.py --nonmatching` links the draft (#52 part 5;
TaskInterior.cpp's `GetInfoForPedToUse` is kept the same way for its callers).
