# `DW_AT_accessibility` gives the access section of a declaration nothing defines

Family: classes

**Symptom:** a member function that's only declared (a payment for a count window, or a declaration Android's header
has and no unit defines) sits under `public:` or `protected:`, and nothing shows which: an undefined declaration emits
no symbol, so the mangled names' difference (`SAXXZ` public, `KAXXZ` protected) links nothing.
`CCheat::GenerateCheatHashKeys` was under `public:` (#3646, a payment, #3499, for Stats.cpp's window at 55a780).

**Try:** read the declaration's `DW_AT_accessibility` in libGTASA's DWARF: `DW_ACCESS_protected` at cheat.h:324 for
this one, and Android's header has it after `protected:` too (cheat.h:129-130, with `DoDebugCheats`, then `public:`).
aud11 (#3655) moved it there, same bytes:

```cpp
    // libGTASA's DWARF declares this (cheat.h:324, protected), as Android's header does (its cheat.h:129-130); no
    // libGTASA unit defines it, nor does PC: a payment (#3499) for Stats.cpp's count window (55a780), ...
    static void GenerateCheatHashKeys();

public:
```

An access specifier adds no symbol and no count, so moving a declaration between sections is free; the DWARF says
where it goes.

**No attribute means the class's default (nmx #3754, aud19 #3761).** In a `DW_TAG_class_type`, a member with no
`DW_AT_accessibility` is private. That's DWARF's default for a class. A `DW_TAG_structure_type`'s default is public.
Only the members that differ from the default carry the attribute. libGTASA's `CCustomBuildingDNPipeline` has
`m_fDNBalanceParam` with none, so it's private, and `GetDNBalanceParam` with `DW_ACCESS_public`. The same goes for
`CVisibilityPlugins::ms_weaponPedsForPC` in Main.cpp's and Renderer.cpp's units. For a data member that something
defines, access does change the decorated name (`@@2` public, `@@0` private), so a unit that declares the class
locally with the wrong section refers to a symbol the owner doesn't define, and needs an alias row. nmx made Main.cpp's
and PopCycle.cpp's local classes private, and PopCycle reads through `GetDNBalanceParam()`. Main.obj's
`?ms_weaponPedsForPC@CVisibilityPlugins@@0V...` and PopCycle.obj's `?m_fDNBalanceParam@CCustomBuildingDNPipeline@@0MA`
are now the names VisibilityPlugins.obj and CustomBuildingDNPipeline.obj define, and both alias rows went.

**A member that libGTASA declares protected or private wasn't read from another class (gvm, #3933).** The attribute also
says which reads the original could compile. libGTASA has `CPed::m_pPedIntelligence` as `DW_ACCESS_protected`
(Ped.h:670, `llvm-dwarfdump --name=m_pPedIntelligence`). So a task that reads it directly isn't the original's text,
unless the task is a friend. The original read it through `GetPedIntelligence()`.
`CTaskSimplePlayerOnFoot::PlayerControlFighter` (687530) reads it from outside CPed, and libGTASA has
`GetPedIntelligence` inlined-call records at 1022 and 1219. Our headers make the member public, and with the getter at
1022 cl 13 is 1131 bytes off from +20, so the two reads stay members, tagged #3818 (TaskPlayer.cpp:891 and 1051).
`m_pEntLockOnTarget` is public (Ped.h:770), so the function's four `GetWeaponLockOnTarget` sites rest on their records
alone. Check the attribute before landing a member spelling of a getter site from another class. An r15c splice of a
member spelling into Android's file needs `-fno-access-control`, because Android's headers keep the sections (gvm's
`kit/acc.sh`).
