# 2026-11-28: #3751 (inc3) the include orders after #4293, and what waits on the precompiled header

**Asked (maintainer, 2026-11-28):** the final build comes from the sources and the original tools only. Take the unclaimed
include/parse-order copies of cpo3's census (102 of its unclaimed 188), now that #4288 and #4293 changed many units'
include expansions. Re-run inc's model on main, search per unit and per header-to-header include for orders the
original's copy order backs, keep own functions at 18, `.bss` order and the count windows, and record what waits on the
precompiled header.

**Answer:**
- **Landed: include lines in three units and one header.** The bytes are the same, 3 objects are better and none
  worse.

  | main 7e5aa8499 | copies out of order | own functions out of place | LINK 7 image, bytes differ (patched) |
  |-|-|-|-|
  | before → after | 478 → **472** | 18 = 18 | 227,173 → **226,865** (225,131 → 224,822) |

  `.text` in place goes 0x3f7d48 → 0x3f7e1e. `.rdata` (99.62%) and `.data` (100%) are as on main. `.bss`: bssdump.py
  on all 473 objects, the same order as main.
- **Most of the rest waits on the precompiled header.** Of the 115 unclaimed own-header rows on main (cen.py's split,
  some copies in two), 61 cross a precompiled header's copies, and the per-unit search finds nothing for them. Of the
  54 between the units' own headers only, most are bound by something else (below).

## What changed

| object | copies, main → this | change | the original's copies |
|-|-|-|-|
| TaskCarAccessories | 2 → 0 | TaskCarAccessories.h no longer includes TaskGoTo.h, and declares `class CTaskSimpleGoToPoint;` (its only use is a pointer member), as Android's header does. TaskCarAccessories.cpp includes TaskGoTo.h right after TaskCarAccessories.h | the header's copies (6456c0-6456f0) come ahead of TaskGoTo.h's SetTarget and WasTaskSuccessful (645700, 645760) |
| script9 | 4 → 2 | PlayerPed.h and 2DEffect.h move up to just before PedIntelligence.h | PlayerPed.h's 492c90, 2DEffect.h's 492cb0, PedIntelligence.h's 492cf0 |
| garages | 3 → 1 | CutsceneObject.h (CEntity through CObject) and handlingMgr.h move up to right after Pad.h | Pad.h's 446f70/80, CEntity::UpdateRwMatrix 446f90, cHandlingDataMgr::GetPointer 446fc0, then CAESound's 446fe0 |

- TaskCarAccessories.h has 16 readers. Every one compiles with the header change alone, and in all but its own unit
  the copies, own bytes and `.bss` are unchanged (each compiled before and after with guided.py's measure).
- garages' remaining copy is VehicleModelInfo.h's SetComponentsToUse, an order inside that one header.
- script9's two left are AtomicModelInfo.h's (492f70, 492f80, after TaskSeekEntity.h's). With AtomicModelInfo.h after
  VehicleModelInfo.h, 3 own functions are held (an inline then calls one defined later).

**Count windows** (`count-windows.py --shifts -2:2`, every count-fragile function): the same as main 7e5aa8499's for
every function. PedGroup 5f8180 `.####`, train 6f8170 `.####`, AEPoliceScanner 4e6f60 `###..`, ControllerConfig
52fe10 `#.###`, and `#####` for the rest. TaskCarAccessories.h's count-fragile readers are carai.cpp and PedGroup.cpp.

## What's left, by unit (unclaimed own-header rows on main)

- **Crossing precompiled copies (61).** streaming 23, carctrl 9, Events 7, AnimBlendUpdate 4, and 1-2 each in script,
  PC_PlantsMgr, carai, cheat, pickups, script3, script7, script10, script12, AnimBlendNode, Camera, Entity, Stats,
  ClothesBuilder, TaskBasic and Heli. In each, the copy out of place is a precompiled header's (Timer.h, matrix.h,
  Quaternion.h, CutsceneMgr.h, Streaming.h, weather.h, PC_PlantsMgr.h, AnimBlendHierarchy.h...) or comes before one.
  Examples:
  - AnimBlendUpdate: the original's order is AnimBlendNode.h (4d12b0), the precompiled Quaternion.h (4d12c0-4d1320)
    and AnimBlendHierarchy.h (4d1350), then AnimBlendAssociation.h, AnimBlendClumpData.h and TaskAnims.h. Putting
    the unit's own four includes in that order gives the own part exactly, but the precompiled copies then come after
    all of them: still 4. Not taken, as it changes no number.
  - Heli and PC_PlantsMgr: weather.h's IsSandStorm and PC_PlantsMgr.h's constructors are precompiled, and their copies
    come before the unit's own (Vehicle.h's, AtomicModelInfo.h's) where the original has them after.
  - cheat: Timer.h's and matrix.h's precompiled copies come ahead of Placeable.h's.
- **Between the units' own headers (54).** Ped 7 (Ped.h's audio includes: cpo3's 131 held functions, a precompiled
  question), carai 6 (Vehicle.h's copies after Ped.h's and Wanted.h's ahead of them; every move changes handlingMgr.h's
  `.bss` constants' order, as inc found), pathfind 3 (inside one header), Entity 3, and 1-2 each elsewhere:
  - PedGroup: guided.py's best move (TaskGangs.h to the top, 4 → 1) moves symbols ahead of CTaskComplexSequence's
    constructor, whose window is -1..+2. Not taken.
  - TaskGoTo: the original has pathfind.h's GetCoors (667310) ahead of Ped.h's copies. Only TaskGoTo.h brings
    pathfind.h in, after TaskAnims.h, so the original's Ped.h side read it first; that's Ped.h's includes, every unit.
  - AudioEngine 2: member destructors that ~CAudioEngine's body calls, not include order (AudioEngine.h's order is
    already the original's).
  - taskallocator 2: CTaskAllocator's constructor ahead of its destructor in one header, and a CPool template copy.
    PedGroup.h first fixes neither.
  - TaskEmergencyServices, TaskCollisionResponse: holds, as inc found.
- **Whole-game header moves** (`opt.py headers` on main + #4293): the model's best are Events.h's Vehicle.h (-3, inc:
  the build differs), Ped.h's audio includes (-3, the holds above), Entity.h's and BaseModelInfo.h's ColModel.h (-2
  each, every unit; not tried for the count room) and less.

## Method

inc's kit (`model.py`, `opt.py`, `guided.py`) on main + #4293, guided.py over the 41 objects with unclaimed rows; then
by hand for each object with `ev.py` (compiles one unit, guided.py's measure: own out, seq2 copies out, `.bss` order,
own bytes) and `tryo.py` (puts a list of include lines in a given order and measures), plus `hinc.py` (the census rows
where one header of an inverted pair includes the other one) for the header-to-header ones. Kit: scratchpad/inc3/,
backed up to ~/.cache/gtasa-maintainer/inc3/.

Gates: see the pull request.
