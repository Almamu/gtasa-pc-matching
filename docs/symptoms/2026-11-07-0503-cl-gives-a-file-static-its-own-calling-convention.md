# `cl` gives a file static its own calling convention

Family: calls

**Symptom:** a function takes arguments in registers no convention names, as `sub_5a42b0` does in eax, ebx, esi and edi, and
its caller sets them up with `lea edi, [esp + 0x10]`, `lea esi, ...`, `lea ebx, ...` and `lea eax, ...` before a bare `call`.

**Try:** declare it `static`, with its one caller in the same file, and write it as usual. `WorkOutRatios(CPedClothesDesc &,
float &, float &, float &)` and `CClothesBuilder::CreateSkinnedClump` both matched at the first try that way, at plain `/O2`.

The other way round, a RenderWare `static` the SDK's compiler left with the standard convention gets one of these from `cl`
13 when all its callers are in the file: baresamp.c's `ImageResampleGetSpan` (#380) took `_nEndX` and `_nY` in edx and ecx.
Made external, it followed the original for its first 0x50 bytes, so that's the only way to compare it for now.
