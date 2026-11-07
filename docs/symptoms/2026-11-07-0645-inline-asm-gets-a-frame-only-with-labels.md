# Inline assembly gets an ebp frame only when it has labels

Family: locals

**Symptom:** a RenderWare function that's all SSE or cpuid code, with explicit registers, sometimes opens with `push ebp;
mov ebp, esp` and reads its arguments at `[ebp + 8]`, and sometimes has no frame and reads them at `[esp + 4]` (after its
own pushes), with a `mov eax, <first argument>` right before the `ret`.

**Try:** it's a C function with one `__asm` block and `return <argument>;` after it, and `cl` 13 picks the frame the same
way the SDK's compiler did: an ebp frame when the block has labels, none when it doesn't, and it pushes whatever callee-saved
registers the block uses. Transcribing the SDK object's disassembly into `__asm`, with the arguments by name (`mov eax,
matrix`), matched all 14 of `driver/common/ssematml.c` (#380) at the first or second try; the one miss had `[esp + N]`
written for an argument instead of its name. A mnemonic is assembled as written, so `pushf`/`popf` give the 16-bit `66 9c`
and `66 9d` that cpuext.c's `_rwCPUHaveMMX` has, where `pushfd`/`popfd` don't. An inline function with an `__asm` block,
like the SDK's `int32fromreal` (`RwInt32FromRealMacro`), is inlined at `/O2`, down to reusing a dead argument's slot for its
control word (palquant.c's `RepresentativeColor`, a draft for another reason).
