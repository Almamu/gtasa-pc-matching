# What a DWARF function-local static costs under cl 13

Family: data

**Symptom:** libGTASA's DWARF says a variable is a function-local static (its DIE before the parameters,
[the DIE-order rule](2026-11-20-0715-a-no-location-dwarf-variable-listed-before-the-parameters-is-a-function-local-static-whose-scope-the-dwarf-cant-show.md)), and you want to know whether declaring it so keeps cl's bytes.

**Try:** it depends on what the static is and whether PC's code reads memory there (sta #3557, sta2 #3562):

- **Unused:** free. cl emits no symbol and no code for it (Cor, nomul, NumCarsGenerated and the others in sta;
  fxEmitter's `axisVertexIndices` and `fadeAreaStart`/`fadeAreaEnd` in FxEmitterBP_c::Render and RenderHeatHaze in
  sta2). It still counts in C1's serial ([11-20-0044](2026-11-20-0044-what-a-pads-unused-local-costs-and-which-zero-code-constructs-cost-the-same.md)).
  Without an initialiser it has no data either: nol4 (#3706) checked the objects after adding
  CGarages::PlayerArrestedOrDied's `static UInt32 GarageToBeTidied;` and HandleBeachToysStuff's `static bool
  bIsFirstBall;`. Only the statics that were already there (Update's `GarageToBeTidied`, `prevBeachBallCreatedPos`)
  were in them, so data placement and coverage didn't change.
- **`static const int` with a constant initialiser:** folded like a `#define`, no `.data` symbol, PC's immediate kept:
  CTaskAllocatorAttack::AllocateTasks' literal 3000 became the DWARF's (404, before the parameters)
  `static const int updatePause = 3000;`, and CTaskAllocatorPlayerCommandAttack's `const int` became `static const int`,
  same bytes.
- **Non-const, never written:** a memory load, as for a file static
  ([11-13-1009](2026-11-13-1009-a-literal-where-the-original-reads-a-writable-float-is-a-static.md)); clang drops it
  and leaves it without a location. CHeli::Render's `ROTOR_MOVING_MAX_ALPHA` (DWARF type plain `int`) as `static int`:
  4 functions differ, as cl loads it. So a no-location DWARF static that mobile reads as a constant was a literal on PC,
  unless PC's code reads it from `.data` (Camera's `TimeS` does: 8cccb4).
- **`static const` aggregate:** cl passes its `.rdata` address where PC builds a copy on the stack, so it differs:
  CEntity::CreateEffects' `axisX/Y/Z` (9 functions of Entity.cpp differ), SetupVehicleUpgradeFlags' prefix tables,
  PlayIdleAnimations' `aIdleAnims`, LoadClothesFile's `whitespace`, CastShadowEntityXYZ's `Xaxis` (try-func 70a040).
- **Written:** cl 13 keeps a store to a static. CWaterLevel::CalculateWavesForCoordinate's `Shad1`/`Shad2` (DWARF
  2614/2615, statics) as statics with our stores are 41 bytes off, and without the stores and reads the caller loses its
  slot (5 failed), so the plain locals stay, tagged #3489.

Where a static form differs, PC's text had something else there, and the DWARF static is mobile's; tag it if our form
contradicts the DWARF, as WaterLevel's and Shadows' are.
