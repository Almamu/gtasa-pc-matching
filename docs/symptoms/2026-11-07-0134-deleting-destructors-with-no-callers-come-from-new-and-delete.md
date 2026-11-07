# Deleting destructors with no callers come from `new[]` and `delete`

Family: classes

**Symptom:** a placeholder in a run of a file's functions is a deleting destructor nothing calls: `test bl, 2` and
`__vector_destructor` for the array half (`sub_4A99B0`, 0x60 bytes), or `call ...D2Ev; test byte ptr [esp + 8], 1; ...
_ZdlPv` (`_ZN10FxSystem_cD0Ev` at `4a9340`, filed under `fxSystem.cpp`), for a class with no vtable.

**Try:** look for a `new T[n]` or a `delete p` of that class in the file. `fxManager.cpp` (#81) emits `??_EFxEmitterPrt_c` for
`new FxEmitterPrt_c[1000]` in `Init` and `UnloadFxProject`, though nothing deletes the array, and `??_GFxSystem_c` for
`delete fxSysPtr` in `DestroyFxSystem`, though that call inlines the destructor and `operator delete` and the copy goes
unused. Both matched as compiled, with no `<new>` (their array half calls plain `operator delete` here), along with the implicit
constructors and destructors of `FxEmitterPrt_c` and its empty base `Particle_c` (`constructor`, `j_nullsub_19_0`,
`sub_4A9110`, `j_nullsub_19_5`), which `__vector_constructor` takes the address of.
