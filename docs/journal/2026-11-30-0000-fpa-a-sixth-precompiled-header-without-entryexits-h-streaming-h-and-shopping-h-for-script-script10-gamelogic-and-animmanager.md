# 2026-11-30: #3751 (fpa) a sixth precompiled header without entryexits.h, Streaming.h and shopping.h, for script, script10, gamelogic and AnimManager

**Asked (maintainer, cpo9's package A, #3751
[7263331437](https://github.com/Almamu/gtasa-pc-matching/issues/3751#issuecomment-7263331437)):** fit package A's
objects (Control, script, streaming, Events) to the original's copy order, backed forms first, then the smallest tagged
form, for LINK 7 linking from sources alone (#4308).

**Answer:** the late precompiled rows of script, script10 and gamelogic aren't late at all once the unit parses the
header itself. The original's copies of entryexits.h's, Streaming.h's and shopping.h's inlines sit in those objects
exactly where the units' own include lines put those headers, if the headers aren't precompiled. So a sixth
precompiled header, precompiled_tlate.h's list without those three, places 13 copies with include lines fitted to the
copy runs. It's a **draft**, as the standing approval names a 4th header (pcl's 5th, #4411, went the same way).

**Why the unit-side forms couldn't do it.** Under the offset merge (docs/symptoms/2026-11-27-1142-*) a precompiled copy
comes after every own record whose `ex` offset is below its `.pch` offset. script.obj's EnableStreaming (463520) sits
after PedIntelligence.h's FindTaskPrimaryByType and nullsub_236, about 180 KB of the unit's own IL in, while its
`.pch` offset is under 0x6800: ilw's floors (#3750 7261871189) say no include order or body move gets there. But
script.cpp includes Streaming.h right after PedIntelligence.h and nullsub_236, and nullsub_237 is defined right after
that line: with the header parsed by the unit, EnableStreaming's copy comes out there. The same holds for the others:

| object | copy (original) | include line, as the original's run has it |
|-|-|-|
| script | EnableStreaming (463520) | Streaming.h, already after PedIntelligence.h and nullsub_236 |
| script | DisableAllEntryExits, GetShopLoaded (463700, 463710) | entryexits.h and shopping.h after TaskCarAccessories.h (SetIsWarpingPedIntoCar, 4636f0), ahead of LoadMonitor.h (EnableAmbientCrime, 463720) |
| gamelogic | ClearEntryExitStack (441200) | entryexits.h after PostEffects.h (EffectsOff, 4411f0), last ahead of the own functions |
| script10 | RequestScript, HasScriptLoaded, GetNumItemsInShop, GetItemInShop (46a570-46a5c0) | Streaming.h and shopping.h after TaskCarAccessories.h (46a560), ahead of TaskSeekEntity.h (46a5d0) |

AnimManager.cpp (on the tlate header before) gets four copies in place under the new header with no change to the
unit: CAnimBlendHierarchy's GetLinkPtr and SetLinkPtr, CAnimBlock() and CAnimBlock::SetName (4d3850-4d38b0).

**What stays where it was, and why:**
- **Changing precompiled_tlate.h itself** gives the same copies, but carai.cpp's UpdateCarAI (41da30) differs by 4
  bytes (its count), so the tlate header and its other units (carai, cheat, record, AERadioTrackManager,
  AEStaticChannel_PC, script12) stay as they are.
- **shopping.cpp** gets its GetPriceSectionName (49aa70) in place under the new header with Streaming.h after
  shopping.h, but its `.bss` changes (CShopping's statics reorder once the unit parses shopping.h), so it stays on
  precompiled.h.
- **entryexits.cpp** under the new header: SetFlag in place, but three own functions go out (held), and Rect.h's and
  Vector2D.h's copies stay out. Not that.
- pickups, World, script6 and Events (CutsceneMgr.h's and weather.h's rows) don't change under it, as those headers
  are still precompiled.

**script.cpp's EnableControlsScript** (4633a0) also comes in place: the original's run has CRGBA's precompiled copies
(463360, 463370), then CCamera::ForceCinemaCam (463390), then CPad::EnableControlsScript (4633a0), then the precompiled
CTimer ones (4633b0, 4633d0), then Entity.h's GetIsStatic (4633e0). So Camera.h and Pad.h go first, ahead of copped.h
(untagged, fitted to the copy run). That puts ForceCinemaCam's `ex` offset at 0x24cf, below CRGBA::operator='s `.pch`
0x4e20, so it needs about 0x2b90 bytes of own IL ahead of it and no more than 0x9332 (GetTimeElapsedInMillisecondsNonClipped)
at EnableControlsScript (Pad.h's IL up to it is 0x416a past ForceCinemaCam). Of the headers Ped.h reads, only
AEPedWeaponAudioEntity.h alone lands in that window (ForceCinemaCam 0x5063, EnableControlsScript 0x91cd), and it
brings no copy into script.obj. It's an IL-only line, so **FAKEMATCH #4414**. The window is narrow (0x165 bytes at the
top), so a change to the tlate list ahead of Timer.h moves it.

**Measured** on main 1c270120e, and again after merging main 15d9cba16 (with #4409 and #4410) into the branch:

| | main 1c270120e | branch on it | main 15d9cba16 | branch merged |
|-|-|-|-|-|
| build | matches | matches | matches | matches |
| copies out of order (seq2) | 142 in 42 objects | 129 in 41 | 139 in 41 | **126** in 40 |
| own functions out of place | 0 | 0 | 0 | 0 |
| LINK 7 image, bytes differ (compact / patched) | 12,494 / 11,063 | 10,416 / 9,429 | 11,912 / 10,481 | **9,840 / 8,853** |
| `.bss` (bssdump) | | 0 of 473 differ | | 0 of 473 differ |

By object: script 8 → 4 (the 4 left are the two stubs, nullsub_236 and nullsub_238), script10 6 → 2
(CustomCarPlatingAvailable and CQuaternion(float ×4)), gamelogic 1 → 0, AnimManager 9 → 5. `count-windows.py --shifts
-2:2` on the merged tree: every fragile function matches at 0, with main's rooms (4e6f60 -2..+0, 52fe10 -1..+2,
5f8180 -2..+1, the rest -2..+2); none of the four units has one. All gates pass on the merged tree.

**Kit:** cpo9's (seq2, imgattr2, cen, mkbyobj, bssdump) and pchc's gatherall.py, which reads a unit's `ex` and `.pch`
offsets in about 13 seconds without a build: that's how the AEPedWeaponAudioEntity.h line was chosen. Backed up to
~/.cache/gtasa-maintainer/fpa/.

**Next:** CutsceneMgr.h's and weather.h's rows (pickups IsCutsceneLoaded, World GetCutsceneObject, script6
SetProcessingCutscene, script12 GetCutsceneOffset and tag.h's GetNumTagged, Events IsRaining) look like the same
case: each is the last copy ahead of the object's own functions or between two of its own headers' runs, so a header
the unit parses itself may place them. That needs those headers out of a precompiled list, so a list for those units;
script can't take it, as taking CutsceneMgr.h out ahead of Timer.h closes its EnableControlsScript window.
