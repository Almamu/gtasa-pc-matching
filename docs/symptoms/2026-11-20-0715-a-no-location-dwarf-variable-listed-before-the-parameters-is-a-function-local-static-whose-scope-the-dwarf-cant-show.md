# A no-location DWARF variable listed before the parameters is a function-local static, whose scope the DWARF can't show

Family: data

**Symptom:** libGTASA's DWARF has a `DW_TAG_variable` with no location among a function's children, and our text (or
Android's) has it as a plain local, often an unused one, or doesn't have it.

**Try:** look at its place in the DIE order. A variable DIE before the first `DW_TAG_formal_parameter` is a
function-local static; a plain local's DIE comes after the parameters (aud4's rule, #3549). sta (#3557) scanned every
subprogram (`fm/sta/scan.py`, one `llvm-dwarfdump` pass, 77 s): 184 matched functions have variable DIEs before their
parameters, 537 variables, and we already declared 476 of them as statics in the function. In a function with no
parameters there's nothing to order against, but LLVM 5 adds the retained no-location locals after the located ones,
so a no-location variable listed before a located local is a static too (4 more found that way). Android's
`dwcmp.fnscope_noloc` doesn't do that: with no parameter to stop at, it calls every no-location variable of a
parameterless function a static. The scans that used it wrongly called 84 variables statics, and nol3 and nol4 went
through them by DIE order (#3703, #3706,
[11-21-1433](2026-11-21-1433-in-a-parameterless-function-fnscope-noloc-calls-every-no-location-variable-a-static-so-split-them-by-die-order.md)).
Five unused locals became statics with the same bytes (CPlayerCrossHair::Render's `Cor`, AddToPopulation's `PlayerForGeneration`,
GenerateRoadBlocks' `NumCarsGenerated`, StreamVehiclesAndPeds' `modelQualityClass`, CheckCameraCollisionPeds'
`nomul`):

```cpp
// unused; libGTASA's DWARF has it as a function-local static (its DIE before the parameters, no location)
static float nomul = 1.0f;
```

and a function's lone labelled static took the DWARF's static's name (CPlane::OpenDoor `TEST_SLIDE_DOOR_CODE`,
CPed::ShoulderBoneRotation `bPlayerShoulderRotation`). Process_Cam_TwoPlayer_Separate_Cars' `static float TimeS =
0.04f` (sta2, #3562) replaced both our labelled `fTimeStepScale` and an invented plain `TimeS`.

The DIE's parent can't say which block the static was declared in: LLVM 5 hoists a block-scoped static's DIE to the
function, so "listed at function level" means nothing for a static. Its declaration line can, read against the rows
round it ([11-20-1706](2026-11-20-1706-a-function-local-statics-declaration-line-places-it-and-one-after-a-tests-row-is-inside-that-tests-block.md),
aud7 and lds4). CShadows::CastShadowEntityXYZ's `Xaxis`, `Yaxis`
and `Zaxis` (Shadows.cpp:3481) are statics by this rule, which takes away the scope reading the #2933 tag had rested on.
Many of the 61 pre-parameter variables we don't declare are mobile code (a static PC's function doesn't use, or one
mobile's compiler folded where PC has a literal); what cl does with each kind is in
[the statics' costs](2026-11-20-0716-what-a-dwarf-function-local-static-costs-under-cl-13.md).
