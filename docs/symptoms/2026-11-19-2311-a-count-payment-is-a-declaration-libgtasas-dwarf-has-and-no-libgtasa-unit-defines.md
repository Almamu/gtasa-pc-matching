# A count payment is a declaration libGTASA's DWARF has and no libGTASA unit defines

Family: locals

**Symptom:** a real header move (an enum the DWARF puts in a header, in place of a .cpp's copy) breaks a count-fragile
function, and the maintainer's ruling (#3296, on #3495) leaves no pad or new status to absorb it: a move is paid with
real declarations, checked with `tools/count-windows.py`, or stays blocked.

**Try:** pay with declarations the original had and that cost no code: libGTASA's DWARF declares them, no unit of
libGTASA defines them (Android's `defsites.py`; run it from a scratch directory, as it writes `build/.cache` under the
working directory), and this build has no storage or code for them. pay (#3507) landed MIRROR_FLAGS_* (zonecull.h,
+9), CActiveSkidmark's states (+4), BIG_MESSAGE_5..7 (+3), eAudioOutputModes and SWIRLS_* in Frontend.h (+10) and paid
with CMBlur's seven in mblur.h (+20, read by Camera.cpp only), 15 of Android's body-less CPad declarations in Pad.h
(+17) and two in Renderer.h (+2); full build matching:

```cpp
// BlurOn, ms_bJustInitialised, pBufVertCount, Initialise, AddRenderFx, CheckWithinHudArea and PosInside are declared as
// libGTASA's DWARF and Android's mblur.h have them (mblur.h:92, 94, 95, 84, 88, 101, 102). No unit of libGTASA defines
// the four functions, and this build has no storage or code for any of them; they pay for the count-fragile units'
// header moves (#3499)
class CMBlur
{
public:
    static bool BlurOn;
    static float Drunkness;
    static bool ms_bJustInitialised;
    static int32 pBufVertCount;
```

- Check a candidate isn't a PC function under another name: Android's `CWeaponEffects::ClearAllCrosshairs` is PC's
  `ClearCrossHairsImmediately` (same body), so declaring it would add a second member for one function.
- Re-run `count-windows.py --reads` after every merge: once #3502 made Vehicle.h include VehicleModelInfo.h, PedGroup.cpp
  read the light enum's header, which a `--reads` run from before the merge didn't list. il-dump of the unit's key
  symbol (PedGroup's `??0CTaskComplexSequence@@QAE@XZ`) confirms it.
- Measure at the header's own place: Camera.cpp's four functions follow additions ahead of TheText and between TheText
  and gHandShaker separately (on 6efb0b487 every byte held only with the two summing to 64, the later at 9 to 17, or
  the earlier at 47 to 50 with the later at 9 to 12), and 51b850 follows a symbol ahead of mblur.h (Camera.cpp's
  line 12), so its top-of-file map (+2..+7) was wrong for header additions (+1..+24 all failed). One pad file serves
  every place and count: `#define PAY_N X` and `#include` of an absolute `padn.h` behind an `#ifdef`, its lines
  `#if PAY_N >= i` / `extern int payPadi;` / `#endif`, with `/DX=N` on the command line.

Left blocked (#3499): AE_SOUND_*, the vehicle light enum, Events.h's queue limits and GROUP_COMMAND_*, all on PedGroup's
5f8180, which has -3..+2 of room ahead of TaskBasic.h and would need +51..+62 more there, against about 23 real
PedGroup-reaching declarations left. The fleet's pay (#3502) paid the other way, removing declarations neither Android
nor the DWARF has; either moves every unit, so whichever lands second re-chooses. Costs and windows are in
[11-19-1947](2026-11-19-1947-the-count-is-c1xxs-symbol-serial-a-pch-keeps-it-and-androids-headers-cant-give-the-originals.md)
and [11-19-1828](2026-11-19-1828-a-header-only-some-fragile-units-read-pays-them-apart-and-a-unit-can-follow-only-what-precedes-one-include.md).

Copy the whole DWARF signature, return type (`DW_AT_type`) included, not only the name and parameters. #3685 declared
`CPostEffects::GetZBufferRasterInfo` as `static void ...(int32 &)`; libGTASA's DWARF (PostEffects.h:457) and Android's
PostEffects.h (:77) return `uint32`. aud15 (#3695) fixed it (PostEffects.h:212); cwpredict gave ALL KEEP with no key
moving. The build was the same both ways, so a wrong return type shows up only against the DWARF.

**Removing an unbacked declaration pays too (cam3, #3832).** A header declaration that neither Android's header nor
libGTASA's DWARF has, of a function defined before every use or never used, can go. It pays as a negative cost. cam3
landed blk2's four count-blocked items, all DWARF-backed: Frontend.h's gallery members for `_pad09` (+4) and
`ChangeLanguage(int8)` (+2), autopilot.h's `ConstrainAreaMin/MaxX/Y` for `_pad52` (+3), and Vector2D.h's `operator!=`
(+4, in the PCH). It paid for them with Placeable.h's two `TransformVector` declarations (-7; Placeable.cpp defines both
before any use, as Android's does), Camera.h's `CameraObscuredByWaterLevel` (-1) and handy.h's
`SetFilterModeOnClumpsTextures` (-3) and `SkinSetBonePositions` (-2). The net was 0 for Camera's 51a740 and
LoadHandlingData's 5bd830. handy.h still has more unused unbacked ones (`ObrsPrintfString` 4,
`RpClumpConvertGeometryToTL/TS` 2+2, `SkinGetBonePositions` 2). They are kept for whoever pays Init_overlay, as only
Camera.cpp and Init_overlay.cpp read handy.h ahead of a key. A declaration that only one other file uses (Object.h's
`IsObjectPointerValid`, VehicleModelInfo.h's `AddVehicleRemapTxd`) can't go without an equally unbacked prototype in
that file.

**What counts as DWARF-only (pay14, #3833).** A member declaration DIE with no libGTASA symbol behind it (check with
`nm -C`) that isn't in PC's `functions.csv` is a backed payment: a member the original declared and never defined. A
member libGTASA *defines* that PC lacks is mobile's addition, not a payment: `COnscreenTimer::Save/Load` (onsctime.h)
and `CScripted2dEffects::Save/Load` (2dEffect.h) belong to mobile's save system. So are mobile-pipeline declarations
(CustomBuildingRenderer.h). pay14 replaced Init_overlay.cpp's five unbacked forward declarations (-6,
[11-22-1800](2026-11-22-1800-a-free-functions-forward-declaration-leaves-nothing-in-libgtasa-so-only-a-call-ahead-of-its-definition-shows-one-existed.md))
with four DWARF-only members, net 0: `static Int32 NumFreeCoronas();` (Coronas.h:132, DWARF :142, +1),
`DebugDrawInternalCamTexture()` and the private `DrawPlate(char *)` (CustomCarPlateMgr.h:42/45, DWARF :80/:84, +3; a
DWARF member with no accessibility attribute in a `class` is private), and `RenderEntityInGlass(CEntity *)` (glass.h:54,
DWARF :116, +2). Spares priced and left: cranes.h's six (DWARF :99-115) and cargen.h's four, 1-3 symbols each, both
read by carctrl too. LoadHandlingData (5bd830) keeps at 0..+48 and at an isolated +50 (that is, -14), and nowhere else.
