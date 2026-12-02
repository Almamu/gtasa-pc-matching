# 2026-12-02: taskallocator.cpp on a precompiled header of its own; FAKEMATCH #4426's IL-only PedGroup.h line goes (#4426)

**Done:** FAKEMATCH #4426 is retired by a `.pch` list. taskallocator.cpp no longer reads PedGroup.h ahead of taskallocator.h for its IL. PedGroup.h is back at Android's place, after Ped.h (Android's taskallocator.cpp:14). The unit's other lines are unchanged, so TaskBasic.h stays first: Android's full order puts 5 own functions out. The unit now compiles with a precompiled header of its own, `src/Game/precompiled_taskallocator.h`:
- precompiled.h's 23 headers;
- seven headers the unit reads that don't reach Camera.h or handlingMgr.h: AEPedSpeechAudioEntity.h, AEPedWeaponAudioEntity.h, Placeable.h, ColModel.h, PedType.h, PedIK.h and AEPedAudioEntity.h;
- Pad.h and TaskGoTo.h;
- taskallocator.h and Pools.h;
- TaskCar.h and formation.h.

**Evidence: the copy run's order.** The original's taskallocator.obj starts with:
- CPedGroupIntelligence::GetPedGroup (69bb30);
- ~CTaskAllocator, ProcessGroup and CTaskAllocator() (69bb40-69bb60);
- CPools::GetTaskAllocatorPool (69bb70);
- then the unit's own functions.

PedGroup.h reaches Camera.h, so the unit parses it (rule E1). Read at Android's place, GetPedGroup is at the unit's offset U 228446, far past taskallocator.h's inlines when the unit parses that header first (1 copy out).

A precompiled inline's copy comes out where the unit's own IL passes the inline's offset in the `.pch` (docs/symptoms/2026-11-25-1428-*). So:
- taskallocator.h and Pools.h, which don't reach Camera.h, go into the `.pch`.
- Enough IL goes ahead of them that their records (P 149479-154495) land past GetPedGroup (U 147021) and short of the first own function, CTaskAllocatorKillOnFoot's constructor (U 183376).
- The seven unit-read headers swing both ways: the unit no longer reads them, which lowers U, and they raise P.
- Pad.h and TaskGoTo.h only raise P.
- TaskCar.h and formation.h go after taskallocator.h. Ahead of it, they hold five AllocateTasks/ProcessGroup bodies to the end of the unit (5 own out); after it, they don't.

**How the list was found.** A search in one-unit compiles of real cl 13. I started from every non-E1 header the unit reads ahead of PedGroup.h, then removed lines greedily while keeping 0 copies out, 0 own out and a margin of at least 2,000 bytes between P(~CTaskAllocator) and U(GetPedGroup). It isn't a known original list.

**Bytes.** All 92 functions are identical with labels normalised; `.bss` and the `_$E` initialisers are the same. In the object's `.rdata`, CTaskAllocator's vtable now comes after CTaskSimpleLookAbout's vtable and its string, which are COMDATs another object supplies. The linked image is unchanged (gates below).

**Gates** (`.wt/incA`, serial; main = bccd4f60a, this = the branch on it):

| | main | this |
|-|-|-|
| build | `matches` 23343eaae1b8ec10 | `matches`, twice (normal exe too) |
| copies out of order (seq2/cen6) | 7 in 3 objects | 7 in 3 objects |
| own functions out of place | 0 of 473 | 0 of 473 |
| adjacent original pairs (pairreg) | | fixed 0, regressed 0 |
| LINK 7 image (`--link-only --link7`) | 206 bytes differ | 206 |
| strict | 20,215 exact, 0 SUSPECT | 20,215 exact, 0 SUSPECT |

Also:
- try-func --all 0 failed; `--nonmatching` builds; check-relocation and data-coverage (0x0 of 0xc3) as main's.
- No non-`.text` symbol moved (12,875). `.bss` 0 of 1,036 objects differ (bssdump).
- objcmp: only taskallocator.obj differs, in its COMDAT order, label numbers and `.rdata` COMDAT order (above), plus the three RenderWare objects whose timestamps differ in every build. Its 92 functions are identical normalised.
- cwprobe --full all -9..+14 at 0, every room as main's. taskallocator.cpp hosts no count-fragile function.
- `count-windows.py --shifts -2:2 --check` passes. Its "52fe10 wider" note is main's (#4805).
- `gen-ide.py --check` passes, run after `git add` of the new header.
