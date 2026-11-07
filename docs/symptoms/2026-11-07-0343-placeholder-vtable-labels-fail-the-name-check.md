# `__clone` and `__m20` labels make a class's constructor fail the name check

Family: tools

**Symptom:** a constructor, destructor or inlined `Clone` has the right bytes but `try-func.py` reports
`870d40: ?Clone@CTaskComplexInvestigateDeadPed@@UBEPAVCTask@@XZ went to CTaskComplexInvestigateDeadPed__clone`, one line per
vtable entry. These read like names, unlike `sub_`, so the check doesn't treat them as placeholders. `__getId`, `__m20`, `__m24`,
`__m28` and `CTask_870DA4__*` do the same. The same goes for `?isRunning@CAiTimer@@QAE_N@Z` at 420e30, which is
`CTaskTimer::IsOutOfTime` byte for byte.

**Try:** rename them across `asm/` and `config/labels/` to the source's mangled names (`_ZNK30CTaskComplexInvestigateDeadPed5CloneEv`,
`...17CreateNextSubTaskEP4CPed`), run `build.py` so the map has them, and compare again. The `__scalar_dtor` labels pass as they are.
