# A class's const static in .bss, set by an initialiser from another const

Family: data

**Symptom:** a `.text$yc` initialiser is just `mov eax, [<.rdata const>]; mov [<.bss>], eax`, and other units' alias rows
put a class's `static const float` at that `.bss` address, though the source defines it with a literal. TaskFlee.cpp's
`CTaskComplexFleeEntity::ms_fSafeDistance`, `CTaskComplexSmartFleePoint::ms_fSafeDistance` and
`CTaskComplexSmartFleeEntity::ms_fSafeDistance` (`852680`-`8526a0`) all copy `CTaskComplexFleePoint::ms_fSafeDistance`
(`86f648`), and `CTaskComplexSmartFleeEntity::ms_fEntityPosChangeThreshold` (`8526b0`) copies
`CTaskComplexFleeEntity::ms_fEntityPosChangeThreshold`.

**Try:** define it from the other constant, `const float CTaskComplexSmartFleePoint::ms_fSafeDistance =
CTaskComplexFleePoint::ms_fSafeDistance;`: `cl` doesn't fold one `const float` into another, so it compiles to the same
initialiser and moves the constant to `.bss`. All four matched. TaskGoTo.cpp has an unnamed one of the same kind
(`852860`, a copy of `CTaskSimpleGoTo::ms_fTargetRadius` that nothing reads), defined under its placeholder `unk_c18db4`.
