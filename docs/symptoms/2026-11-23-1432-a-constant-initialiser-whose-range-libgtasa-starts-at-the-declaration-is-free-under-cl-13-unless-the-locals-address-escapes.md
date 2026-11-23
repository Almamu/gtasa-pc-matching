# A constant initialiser whose range libGTASA starts at the declaration is free under cl 13, unless the local's address escapes

Family: locals

**Symptom:** libGTASA's location list gives a local a constant (`DW_OP_constu k, DW_OP_stack_value`) from an offset
near the top of its block. Android's text has `T x = k;`, and ours declares the local bare and assigns it later, or
never assigns that constant at all.

**Try:** add the initialiser, after the two checks below, and keep it only where whole-file try-func is identical. cro
(#3944) scanned every local with a constant location entry in a matched function: 3,482 locals in 1,668 functions. It
compiled all 269 of Android's units with r15c and compared each local's constant entries with libGTASA's. Android's
text gives the same entries for 2,832 of them and different ones for 817. cro added `= k` in 14 functions, all with
the same bytes. These include `CAESoundManager::Service`'s `ContenderSoundVolume` (AESoundManager.cpp:563),
`CTimeCycle::CalcColoursForPoint`'s `AmbientMult = 1.0f` (TimeCycle.cpp:841),
`CEntryExit::GenerateAmbientPeds`' `PedsToSpawn = 5` (entryexits.cpp:929), `C_PcSave::PopulateSlotInfo`'s `FileHandle`
(PCSave.cpp:92) and `CTaskSimpleSwim::ProcessControlInput`'s `fReturnRate = 0.95f` (TaskPlayer.cpp:1726). cl 13 drops
a constant store that nothing reads, as long as the local's address doesn't escape.

- **Check the program point first.** The initialiser starts the range at libGTASA's offset only when the declaration
  sits where the DIE's `decl_line` puts it. In `CCam::Process_M16_1stPerson` (5105c0), `StickBetaOffset` and
  `StickAlphaOffset` are DIEs 5905 and 5906, right after `MaxRotationDown` (5904). All three are constant from +0x2a.
  Ours declared the two offsets about 140 lines further down. cro moved them up behind `MaxRotationDown` with `= 0.0f`
  (Camera.cpp:3273-3274).
- **An escaping address keeps the store, so PC's bytes can rule the initialiser out.** In
  `CFileLoader::LoadVehicleObject` (5b6f30), `wheelId` is constant 0 from +0x12, and `wheelScale` and `wheelScaleRear`
  are 1.0f from +0x2a and +0x2e. After that all three are on the stack. Android's `int32 wheelId = 0; float wheelScale
  = 1.0f, wheelScaleRear = 1.0f;` reproduces those entries under r15c. Their addresses go to `sscanf`, so cl 13 keeps
  the three stores and is 1064 bytes off from +0x15. PC has none of them. `CTimeCycle::Initialise`'s `fDirLightMult`
  (DIE 3614) is 1.28f from +0x1e. With the initialiser, cl 13 is 953 bytes off from +0xf and needs a 1.28f constant
  that PC's .rdata doesn't have. Both sites are RV notes (FileLoader_overlay.cpp:1793, Init_overlay.cpp:1574), because
  PC's own text has no initialiser there.
- **Equal offsets don't separate the forms.** When the constant's first use comes right after, clang starts the range
  at that use wherever the store is. `CCarCtrl::ChooseModel` (424ce0) has `Gang` constant 0 over [+0x1ce,+0x1ea). An
  initialiser, a later `Gang = 0;` and Android's form all give that list, so ours (`Int32 Gang = 0;`,
  carctrl.cpp:4291) is undetermined, not backed.

This extends [11-15-1519](2026-11-15-1519-what-libgtasas-location-lists-settle-and-what-they-dont.md): a range that
starts at the declaration comes only from the initialiser. It works the same way as
[11-21-1657](2026-11-21-1657-an-unused-locals-constant-dwarf-location-is-its-initialiser-when-nothing-else-assigns-it.md),
which covers locals that nothing reads, but here the locals are live. A range that starts after a call or a statement
is an assignment there instead
([11-20-0306](2026-11-20-0306-a-constant-range-that-starts-after-the-declarations-with-a-line-0-row-is-a-statement-not-initialisers.md)).
cro's kit is in `~/.cache/gtasa-pc/fm/cro/kit/`. `scan1.py` lists libGTASA's constant locals, `acomp.py` and `acmp.py`
compile Android's units and compare the entries, and `vloc.py OBJ MANGLED [names]` prints one function's locals with
their ranges as offsets from its start. The leads are in `cro-result.txt` and `cand1.txt`. They include the 817 locals
whose entries Android's own text doesn't reproduce. For 285 of them, Android's compile has no constant entry at all,
for example `GetDefaultCopCarModel`'s `desiredCopCar`, 0x20b from +0x18. Each of those is a constant assignment that
both texts lack or place somewhere else.

**The second round (cro2, #3957).** cro2 sorted cro's 817 locals by where libGTASA's first constant range starts. It
starts at the declaration's own program point when the instruction before the range belongs to a line above
`decl_line` and the one at its start to a line at or after it. There were 66 such locals with no initialiser in ours
and 173 that ours already initialises. For the other 509 the range starts later (`~/.cache/gtasa-pc/fm/cro2/tri1.txt`).
For the 66, `kit/sp2.py` splices `= k` at Android's declaration, compiles it with r15c and compares the start offset.
cro2 landed 29 locals in 22 functions that way, each with the same bytes. Fifteen are audio locals (`= 1.0f`, `= -1`,
`= -100.0f`, `= 0`). One is `CRenderer::ScanSectorList`'s `i` (Renderer.cpp:1026), which is 5 over [+0x14,+0x172) and then 4.
Ours set `i = 5;` just before the loop, and a splice of that gives no such range, so it is now `int32 i = 5;`.

Two more locals are tagged #3818, because the backed form changes bytes that PC's bytes don't rule out:

- `CAEVehicleAudioEntity::ProcessPlayerTrainBrakes`' `fLinearSpeed` (DIE 9543) is 0 over [+0x20,+0x42). That is
  Android's `= 0.0f` with no else, and ours sets it in an if/else, which gives no such range. Android's form is 29 bytes
  off from +0xf (AEVehicleAudioEntity.cpp:6874).
- `COMMAND_GET_SEQUENCE_PROGRESS`' `iProgress` (1634) is -1 over [+0x16b6,+0x16d2). That is Android's `int iProgress =
  -1;` with a single `!=` test, and it is 4848 bytes off from +0x33 (script9.cpp:1121-1125).

One more escaping address got an RV note. `CFont::ProcessCurrentString`'s `PreviousColourTokenUsed` (1526) is 0 from
+0x3c, and its address goes to `ParseToken`. As an initialiser it is 716 bytes off from +0x11 (font.cpp:1205-1208). The
range didn't pick a form there anyway. Under r15c, ours, an assignment after the colour copy, also starts it at
+0x3c, as with `Gang` above. The same holds for `CCarCtrl::PickNextNodeRandomly`'s `bComingOutOfOneWayStreet` (5037,
0 from +0x12 and then 1). Ours assigns `false` as the first statement after the declarations (carctrl.cpp:5416), which
is the same program point, and cro2 found the same for the streaming `radius` locals, `CText::Load` and
`CCoronas::Update`. Those stay undetermined. Where a splice of Android's initialiser doesn't give libGTASA's list
(`WeaponReload`'s `SoundID`, whose body in libGTASA is mobile's, `IsRespondingToEvent`'s `b` at +0xa against +0x14,
`PlayIdleAnimations`' `bFoundAnim`), nothing was changed.
