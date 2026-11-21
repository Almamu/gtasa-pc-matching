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
