# An include line is copies-only when the original's run has that header's own copies there, and IL-only when it's there for byte room

Family: calls

**Symptom:** an include line was placed by measuring the original's object, and you need to know whether it goes in
untagged with a comment (12:43Z, #3750 [7239428035](https://github.com/Almamu/gtasa-pc-matching/issues/3750#issuecomment-7239428035))
or as a FAKEMATCH under its own issue (the user's 14:21Z ruling, #4331). The rulings are in
[the copies-only file](2026-11-28-1540-since-the-12-43z-ruling-an-include-line-placed-by-the-originals-copy-run-goes-in-untagged-with-a-comment-and-libgtasas-file-tables-cant-place-one.md).
What tells the two kinds apart is what the original's object has at the line's place:

- **Copies-only:** the original's copy run has copies of that header's own inlines at that point, between the copies
  of the headers around it. The line places a header whose copies show up there.
- **IL-only:** the original has no copy of the header there. What's proven is that the unit had parsed more of its own
  IL ahead of some body (a `.pch` gap or a hold), and the header is one of several that would give it.

**Try:** grade each line against the original's addresses, as aud133 and aud134 did. By example:

| line | what the original has there | kind |
|-|-|-|
| Gangs.cpp's Ped.h (src/Game/Peds/Gangs.cpp:8-10, #4332) | no Ped.h copy: ChooseGangPedModel needs at least about 0x4264 bytes more IL of the unit's own ahead of it | IL-only, `FAKEMATCH (#4331)` |
| ClothesBuilder.cpp's Ped.h (src/Game/Clothes/ClothesBuilder.cpp:18-20, #4332) | no Ped.h copy: about 0x5100 more IL ahead of OctTree.h, after the precompiled GetStreamingBuffer copies (5a4110, 5a4120) | IL-only, `FAKEMATCH (#4331)` |
| PedIntelligence.cpp's TaskGoTo.h after TaskSecondary.h (:13-15, #4335) | TaskSecondary.h's GetControlType (5fea10), TaskGoTo.h's GetMoveState (5fea20), then PedIntelligence.h's bodies from 5fea30 | copies-only |
| PedGroup.cpp's TaskAnims.h after PedGroup.h (:20-23, #4335) | CTaskSimpleChat's copies (5f65a0-5f6650) after PedGroup.h's (to 5f6590), ahead of TaskBasic.h's (from 5f6660) | copies-only |
| Init_overlay.cpp's WeaponModelInfo.h (src/Game/Core/Init_overlay.cpp:2203-2205, the maintainer's #4337) | CWeaponModelInfo::SetWeaponInfo (5bcf20) after CStreaming::ReadIniFile (5bccd0), ahead of CWeaponInfo::FindWeaponFireType (5bcf30) | copies-only |
| TaskBasic.h's PlayerPed.h (src/Game/Task/TaskBasic.h:14-17, #4333) | CTaskTimer::Stop (62ebc0), CollectBusFare (62ebe0), GetBus (62ebf0) | backed by Android's text too: its TaskBasic.h brings Events.h, which brings Ped.h (:11) and then PlayerPed.h (:14) |
| script12.cpp's door.h (src/Game/Control/script12.cpp:37-41, #4333) | CDoor::RetDoorAngle (4745f0) between SetObjectScale and GetFlag | copies-only, and a header the file uses: it calls RetDoorAngle itself (:1841, :1843) |

aud133's audit of #4333 (#3750 [7241945880](https://github.com/Almamu/gtasa-pc-matching/issues/3750#issuecomment-7241945880))
and aud134's of #4335 ([7242983673](https://github.com/Almamu/gtasa-pc-matching/issues/3750#issuecomment-7242983673))
show the checks that make a grade:

1. **Disassemble the original at each address of the run** and match it to the body, not just the name in
   config/matched. 4745f0 is `fld [ecx+0xc]; ret` (RetDoorAngle), 62ebe0 adds 5 to `[[ecx+0x480]+0x80]`
   (CollectBusFare).
2. **Take each line out in turn.** script12 without door.h stays at 6 copies out, door.h alone puts RetDoorAngle ahead
   of Object.h's copies, and Weapon.h alone in gamelogic leaves GetModel early from clothes.h's old line. A line that
   changes nothing when it's taken out isn't placing anything.
3. **Check the count maps.** crX cwprobe `--full` with the same 64-shift maps as main's means the line gives no byte
   room, so it isn't paying for anything.
4. **Check the renumbered labels.** aud133's `fm/aud133/kit/bij.py` (zsrv's scratch) checks that the `$L`/`$T` names
   map one to one across every section's relocations and COMDAT keys, which a normalised compare can't see.

A copies-only line can still cost count room. PedGroup.cpp's TaskAnims.h moves 5f8180's key -7, and #4335 paid for it
with real declarations
([the payment file](2026-11-28-1901-a-payment-of-real-declarations-is-paid-in-every-window-the-header-reaches-so-it-moves-other-units-rooms-and-can-block-later-payments.md)).
The line stays copies-only, as the cost is paid by something else. And an IL-motivated line can turn into nothing at
all: TaskGoTo.cpp's ColSphere.h (src/Game/Task/TaskGoTo.cpp:3, #4066) is a repeat now, and deleting it gives an
identical object (rch, #3750 [7243859666](https://github.com/Almamu/gtasa-pc-matching/issues/3750#issuecomment-7243859666)).
