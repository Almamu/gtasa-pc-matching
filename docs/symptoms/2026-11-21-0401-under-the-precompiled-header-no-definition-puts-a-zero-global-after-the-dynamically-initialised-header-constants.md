# Under the precompiled header no definition puts a zero global after the dynamically initialised header constants

Family: data

**Symptom:** the original's `.bss` for a file has a zero global after the header constants that the file works out at
startup, and ours puts it ahead of them. AnimBlendAssociation.cpp's section is b4ea04-b4ea0c: `MIN_HORIZONTAL_ACCEL`
(Camera.h's, written by the file's initialiser at 84bed0) at b4ea04, then `gbInAnimCallback` at b4ea08 (libGTASA's only
variable between AnimBlendAssociation and AnimBlendUpdate, AnimBlendAssociation.cpp:25). The old data row started the
file at b4ea00 with `gbInAnimCallback`, which matched only because both were zeros: b4ea00 is d3d9raster.c's
`VideoMemoryRastersFreeList`.

**Try:** nothing plain gives it. cl 13 under `/Yu` put `gbInAnimCallback` ahead of the header constant in every form
datF tried (#3661): `bool gbInAnimCallback;`, `= false`, defined ahead of the includes, and declared in a
`GTASA_PCH_FILE` header. A zero global goes with the zero-initialised ones, after the plain ones and always ahead of
the dynamically initialised header constants
([11-20-1342](2026-11-20-1342-under-the-precompiled-header-zero-initialised-globals-follow-the-plain-ones-in-definition-order.md)).
`__declspec(selectany)` gives it a COMDAT section of its own, which the data row places at b4ea08, as a tagged
workaround:

```cpp
// FAKEMATCH (#3658): Android's and libGTASA's (AnimBlendAssociation.cpp:25) global, which nothing on PC reads. ...
__declspec(selectany) bool gbInAnimCallback;
```

PC reads it nowhere, so no code tells what it was. Whether the original's file was built some other way (protCheck.cpp's
constants also point at a build without the precompiled header,
[11-21-0057](2026-11-21-0057-protchecks-header-constants-come-out-in-the-originals-order-only-without-the-precompiled-header.md))
is open.
