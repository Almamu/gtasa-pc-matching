# A local struct's constructor is emitted out of line, once per function

Family: classes

**Symptom:** a run of identical 16-byte functions (`push esi; mov esi, ecx; call <base ctor>; mov eax, esi; pop esi; ret`)
with no callers, just before the functions that use them, while those functions call the base constructor directly.

**Try:** they're the inline constructors of local classes, one per enclosing function, even with identical bodies.
`CFileLoader::LoadCollisionModelVer4`, `Ver3` and `Ver2` each declare `struct CColModelFile { CBoundingBox m_box; ...;
CColModelFile() {} }`, and cl inlines the constructor in each and also emits `??0CColModelFile@?1??LoadCollisionModelVer4@...`
and the other two out of line, in that order (`537550`, `537560`, `537570`, #153). `llvm-objdump -t` on the object gives
their order.
