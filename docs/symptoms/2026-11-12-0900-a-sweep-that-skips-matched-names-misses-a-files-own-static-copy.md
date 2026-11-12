# A copy sweep that skips names already matched misses a file's own static helper

Family: tools

**Symptom:** a still-asm slot between a file's matched functions whose bytes, relocations masked, equal a function its
object emits, but no sweep has named it, because that name is already matched at another address. File-local helpers
share names across files: `GetFXMatEnvTexture` is matched in CustomBuildingDNPipeline.cpp (5d6eb0) and
CustomBuildingPipeline.cpp (5d7b40), and CustomCarEnvMapPipeline.cpp's own copy (5d89d0, between its functions, filed
under clouds.cpp) stayed in asm. Ours was `inline`, which took the argument from the stack; the original reads it from
`eax`, as a `static` called in the same file does (docs/decompiling.md's register-argument row). Android's is `static`.

**Try:** compare each slot with every function of the objects of the matched rows on either side of it, keeping names
that are matched elsewhere, and list the slots where only one name fits. For a hit whose name is matched in another file,
check whether the name is `static` there: a static one can be recorded again under the same name, as each file's is its
own, where a second copy of one header inline can't (the link fails with a multiple definition).
