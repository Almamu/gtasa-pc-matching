# cl writes a file's own `.rdata` constants in definition order, so define them as one block in the original's order

Family: data

**Symptom:** a file's own `static const float`s are all there with the right values, but its `.rdata` run (still an
asm placeholder) has them in another order, and the file keeps the exe's function order, so defining each constant
next to the function that reads it gives no useful order. Vehicle.cpp's 871d88-871e30: ours had the auto-aim angles
first, then the seaplane's, then the headlight, the stall angle, the rotor and tow constants.

**Try:** sort them by the addresses the original reads them from and define them as one block at the top of the file,
after the includes, in that order; cl 13 writes them in definition order after the header constants. datA (#3640) did
this for Vehicle.cpp's 39 constants and placed the run (the asm file went, same bytes everywhere):

```cpp
// The file's own .rdata (871d88-871e30): its constants in the order the original defines them, after the header
// constants (MAX_HORIZ_MOUSE_ACCEL, HEADER_CONST_3_6, HEADER_CONST_50). ...
static const float VEHICLE_BILLS_EXTENSION_LIMIT = 1.0f;
static const float PLANE_STALL_ANGLE = 20.0f * PI / 180.0f;  // PC's (871d98): Android's is 42 degrees
static const float ROTOR_TURN_SPEED = 0.2f;
...
static const float HEADLIGHT_ZR350_ANGLE = 40.0f * PI / 180.0f;
static const float HEADLIGHT_ZR350_RATE = 0.01f;
```

The order turned out to be mostly Android's order of the functions that read them (FlyingControl,
BladeColSectorList, ProcessBoatControl, ApplyBoatWaterResistance, DoBoatSplashes, UpdateTrailerLink,
UpdateTractorLink, GetPlaneGunsAutoAimAngle, DoVehicleLights), with the PC-only `VEHICLE_BILLS_EXTENSION_LIMIT`
(871d94) first, so where Android's functions are known the order can be read off them and checked against the
addresses.

**No `extern` needed (wcf, in #3645):** watercannon.cpp declared its 14 constants `extern "C" const float` with the
asm holding the values, and Stats.cpp declares its TweakFloats `extern const float` at the top and defines them as
external `const float`s, so that cl reads them from the file's data instead of folding them. Neither is needed for that.
Defined as libGTASA's DWARF has them, file-level statics (parent the compile unit, no `DW_AT_external`) right before
the functions that read them, cl 13 still writes them as the file's own named `.rdata` in definition order, not as
`__real@` constants, and the reads stay loads. watercannon.cpp's 872a28-872a5c came out the same, with its 14 alias
rows gone and no tag:

```cpp
// libGTASA's DWARF: two TweakFloats of this file (no DW_AT_external), declared at 326-327, right before PushPeds (330)
static TweakFloat WATER_CANNON_SPEED_FRACTION = 0.1f;
static TweakFloat WATER_CANNON_PUSH_FRACTION = 0.1f;
...
// libGTASA's DWARF: twelve TweakFloats of this file, declared at 530-545 in groups of 3, 3, 2, 2, 2, right before
// FireTruckControl (551), ...
static TweakFloat PLAYER_FIRETRUCK_ELEVATION_MAX = DEGTORAD(20.0f);
```

(`TweakFloat` is Entity.h's `typedef const float`.) Two blocks defined apart still form one run, as their readers come
in that order. Stats.cpp's four blocks are a lead for the same change, but 55a780 is count-fragile, so it needs
`try-func.py --all`.
