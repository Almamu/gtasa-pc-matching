# A macro missing from the SDK headers compiles to a call

Family: tools

**Symptom:** a RenderWare function comes out far too short, with a frame too small and a `call` where the original has a
long run of x87 code. `RpHAnimHierarchyUpdateMatrices` (#349) was 0x8c0 bytes against the original's 0x9b0: Android's
`RpHAnimKeyFrameApplyMacro` isn't in the PC SDK's `rphanim.h`, where the same macro is `RpHAnimKeyFrameToMatrixMacro`, so C
declared it implicitly and compiled a call to `_RpHAnimKeyFrameApplyMacro`. Nothing failed: the compare just differed.

**Try:** when a RenderWare file's sizes are off, list its object's relocations (`llvm-objdump -dr build/src/<unit>.obj`,
the `REL32` targets) and look for names that are macros in Android's source. Use the PC header's name for the macro.
