# ClumpModelInfo.cpp's inlines are filed under BaseModelInfo.cpp

Family: game

**Symptom:** eight small placeholders between `CBaseModelInfo::Shutdown` and `CClumpModelInfo::Init`, filed under
`BaseModelInfo.cpp` (#90) and left there as nothing shows their class: `4c4da0` (`jmp GetFirstAtomic`), `4c4db0` (`jmp
GetAnimHierarchyFromClump`), `4c4dc0` (a skinned clump test), `4c4df0`, `4c4e00`, `4c4e10` (`m_flags & 0x100`, `0x200`,
`0x800`), `4c4e20` (`jmp strcasecmp`) and `4c4e30` (a bare `ret`).

**Try:** they're what `ClumpModelInfo.cpp` (#91) emits before its own functions
(`*used-inlines-are-emitted-before-the-file-that-uses-them*`): compiling Android's file lists `GETATOMICFROMCLUMP`,
`GETANIMHIERARCHYFROMCLUMP`, `IsClumpSkinned`, `GetIsAnimated`, `GetHasComplexHierarchy`, `GetWasCollisionStreamedWithModel`
and `CGeneral::faststricmp` among its symbols, whose bodies are these, and Android's file starts with an empty `CheckBones(RpHAnimHierarchy *)`
right before `CClumpModelInfo::Init`. They weren't compared yet, as #90 is someone else's chunk.
