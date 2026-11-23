# 2026-11-23: col, the COLMISSION colours from source (#2746)

**Asked:** asm/rdata's 859f2c, 85a32c, 866968 and 872680 (the unread colour copies in script4.cpp, script9.cpp,
Radar.cpp and Shadows.cpp, symptom 2026-11-21-0826) from source. That means specialfx.h's COLMISSION\* as Android has
them, the reads as Android's text has them, and the +4 in the precompiled header paid with backed declarations next to
specialfx.h (fmc's 2026-11-23-0600).

**Done:**
- specialfx.h defines `static const RwRGBA` COLMISSIONMARKER, ARROW, TUBE and TORUS (Android's specialfx.h:165-168, the
  DWARF's :176-179), with PC's tube alpha of 32 and the RV note m_colDiamond has. script4.cpp (DrawScriptSpheres and
  COMMAND_DRAW_SPHERE), Radar.cpp (Draw3dMarkers) and Shadows.cpp (RenderIndicatorShadow) read COLMISSIONMARKER's
  red, green and blue as Android's script4.cpp:1157 and :1868, Radar.cpp:1066 and Shadows.cpp:2196 do. The code is
  the same, and each file's `.rdata` gets its copy after the header floats, so the three rows (859f20, 86695c, 872674)
  grow by 4 and asm/'s 859f2c, 866968 and 872680 go.
- script9.cpp is left as it was, writing the numbers, with a note. Android's reads (script9.cpp:652-665) give the
  same code, but under the precompiled header cl puts the two copies torus first, where the original's 85a32c has the
  tube first (symptom below). So its 8 bytes stay in asm/.

**Payment** (64 at PedGroup.cpp's key, CTaskComplexSequence's constructor: 47937 on origin/main, 48001 here), all ahead
of weather.h's include of AEWeatherAudioEntity.h:
- specialfx.h, 43: the colours (4); CLightFxs moved from specialfx.cpp to its home (Android's specialfx.h:359-371, the
  DWARF's :291-302) with its five functions, as fmc's #3891 left it (32; specialfx.cpp keeps the definitions);
  `C3dMarkers::m_colDiamondMat` (Android's :267, 2); CMirrors' `reflBuffer[2]`, `RenderReflections()` and
  `RenderReflBuffer(bool)` (Android's :407, :418, :423, 5). These are libGTASA's car reflections, which PC doesn't have.
  `RenderMirrorBuffer(bool withZ)` isn't used, as PC's takes no argument.
- matrix.h, which specialfx.h is the first to include, 16: `CCompressedMatrix` (Android's matrix.h:174, 9; PC's save
  structures use the unaligned one), `SetScale`, `SetRotate` and `Scale(const CVector &)` (Android's :77, :89, :113, 6)
  and `typedef uint32 fakePtr` (:11, 1).
- Renderer.h, 1: `ConstructReflectionList()` (Android's Renderer.h:51).
- TxdStore.h, 4: `ms_curName[64]` and `ms_storedName[64]` (Android's TxdStore.h:33-34, libGTASA's texture database
  names).
Each is in Android's header and the DWARF's. None has a PC definition, and none changes code or a layout.

**Why there:** the first fit (V1) was specialfx.h 39 + 4, CWeather's Stored\_\* 10 (Android's weather.h:87-91),
PC_PlantsMgr.h's two DWARF-only `_ProcessEntryCollisionData` 6, tag.h's RenderCB/CreateTagPipeline 3 and
loadingscreen.h's IsPaused/Paused 2. It came to 64, and count-windows.py --shifts 0:0 kept every fragile function but
4e6f60 (PlayLoadedDialogue). weather.h's first line includes AEWeatherAudioEntity.h, which brings CAESound and
AESoundManager into the precompiled header, and 4e6f60 reads them. Scratch pads (never committed) showed it matches
only with 64 paid ahead of that include. 43 to 63 all differ. So nothing could be paid after weather.h's top, and
the last 21 came from what's ahead of it
([symptom](../symptoms/2026-11-23-0640-weathers-audio-headers-are-in-the-precompiled-header-so-a-payment-after-weather-h-leaves-the-scanners-sound-symbols-behind.md)).
With the payment above, count-windows.py --shifts 0:0 keeps all 19 fragile functions, and build.py `matches`, which
covers the changed units' `.bss` (specialfx.cpp's definitions didn't move).

**Candidates not used,** for the next header payment: CWeather's Stored\_\* (10), PC_PlantsMgr.h's two (6), tag.h's
(3) and loadingscreen.h's IsPaused/Paused (2), all after the audio headers, so only for a change after weather.h's
top. FileMgr.h's ReadBytes/Read_old/fileDataArea (10), TxdStore.h's AddTxdSlot/3, SetCurrentTxd/2, SetTxd/2 and the
two DB pointers, and Draw.h's SetFOV/2 are mobile signatures or types. AnimBlendSequence.h's ABS_FLAG\_\* enum (5) is
Android's alone.

**Counts:**
- asm/ data: `.rdata` 0x3af in 14 files to 0x3a3 in 11 (the three 4-byte copies); `.data` 0x217 in 6 and `.bss` 0xb8
  in 3, unchanged (after #3898).
- `link7.py --compare`, origin/main 6394b890e (before #3898) / after (on 63e34d2be):
  - by input section group: `.rdata` 274 of 335 (5 displaced) / 274 of 335 (5); `.data` 216 of 218 / 216 of 217
    (#3898's); `.bss` 239 of 241 / 239 of 241;
  - by output section: 0003 277 of 345 (32 at the original's address) / 277 of 345 (33); `.rdata`'s equal bytes
    26.81% / 27.49%, and in place at the reference link's input sections 0xaaca / 0xac2b (14.83% / 14.95%).

**Learned:** a header's place in the precompiled header is where its first includer brings it, and weather.h brings
the audio headers in at its top, so a payment for a change in specialfx.h has to be complete before weather.h. Under
the precompiled header, cl emits a unit's copies of header `static const` aggregates in the reverse of the order the
unit first reads them (built without it, script9's come in the original's order), which is one more clue about how the
original's precompiled header was made (hdr's #pragma hdrstop work).

**Gates** (on 63e34d2be + this branch): build.py `matches`, original 23343eaae1b8ec10, patched equal to
config/gta_sa_patched.sha256, try-func --all 0 failed, --nonmatching --link-only built, check-relocation 0 bytes with
no pointer to explain them, link7.py --nonmatching --check exit 0, gen-ide.py --check exit 0, check-build-tools.py 0
problems.
