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

**The access level picks the sites, not the spelling (acc, #3950).** acc checked every direct member access in our cl
13 code against libGTASA's levels, using a clang AST (`~/.cache/gtasa-pc/fm/acc/accscan.py`, with the DWARF's class
table from `dwclasses.py`). gvm's sites all hold. Each of those members is public in the DWARF, or, for
`CTaskSimpleHoldEntity::m_pHoldEntity` (protected), is read from a member of its own class. A forbidden access still
doesn't mean the original called an accessor, because libGTASA's DWARF has no `DW_TAG_friend` at all (`llvm-dwarfdump
--debug-info | grep -c DW_TAG_friend` gives 0). The reading class may have been a friend. So acc changed a site only
where the row's columns, an r15c splice or Android's from-source text show the accessor there. That gave eleven
accesses in six files, all with the same bytes. The column evidence is in
[11-23-1635](2026-11-23-1635-a-reference-accessor-of-a-global-object-leaves-no-inlined-record-so-only-the-columns-shift-shows-it.md).
The two PC-only sites have no libGTASA copy, so acc rested them on the access level and on the class having only one
accessor for the member: `_IsLocTriVisible`'s `GetInverseMatrix()`/`GetMirrorInverseMatrix()` (PC_PlantsMgr.cpp:221,
224) and `LoadSettings`' `CRenderer::SetLodDistanceScale` (Frontend_PC.cpp:330). aud35 (#3963) found more for both.
libGTASA's own CMenuManager writes `ms_lodDistScale` through the setter, with inlined `SetLodDistanceScale` records at
Frontend.cpp:2203 and 2637. The two-test idiom in `_IsLocTriVisible` is the one in the `CCamera::IsSphereVisible(posn,
radius)` inline of Android's Camera.h. That inline (Android's Camera.h:932, 935) passes `&GetInverseMatrix()` and
`&GetMirrorInverseMatrix()`, and came in with d5c3ecf, "IsSphereVisible as the DWARF shows it". So the access level
alone doesn't back a PC-only accessor. The class's own mobile code using it, or a DWARF-backed inline of that class
using it for that member, does
([11-23-1817](2026-11-23-1817-a-file-local-body-for-a-header-inline-is-backed-only-while-that-file-is-its-only-user-so-a-second-user-tags-the-copies-and-keeps-the-reads.md)).

The other 290 forbidden accesses stay as they are, and `final.tsv` in the same folder lists them all. In 101
`m_cameraMatrix` sites no column lies right of the member, so nothing shows its length. `CScriptedBrainTaskStoreEntry`'s
DWARF class has no accessor at all. At some sites PC's bytes rule the accessor out (RV). `CPed::m_eMoveState` has no
attribute in libGTASA's `DW_TAG_class_type` CPed (Ped.h:679, at 0x450), so it is private on mobile. But PC's
`CPed::SetMoveState` is out of line (5dec00), and PC's 20 stores to the member are direct, so on PC they can't have
gone through the setter (the existing comments at phones.cpp:66 and PlayerPed.cpp:861 say so). acc also listed 282
members that our headers declare at another level than the DWARF (`final-hdr.tsv`) and changed none of them.
