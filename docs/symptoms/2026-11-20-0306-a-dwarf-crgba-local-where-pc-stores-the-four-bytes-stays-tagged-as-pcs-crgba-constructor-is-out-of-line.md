# A DWARF `CRGBA` local where PC stores the four bytes stays tagged, as PC's CRGBA constructor is out of line

Family: classes

**Symptom:** libGTASA's DWARF declares a colour local as a `CRGBA` (Android's text has `CRGBA x(r, g, b, a)`), and PC's
code stores its four bytes in place, which our `RwRGBA x = {r, g, b, a};` matches. With the DWARF's `CRGBA x(...)`
cl 13 calls PC's out-of-line `CRGBA::CRGBA` (7170c0, color.cpp) and the function differs. p3c (#3534) measured four:

| function | DWARF line | `CRGBA x(...)` differs (the tag's count) |
|---|---|---|
| CClothesBuilder::CreateSkinnedClump (5a69d0), `white` | 685 | 442 bytes |
| CPostEffects::HeatHazeFX (701780), `colDummy` | 4252 | 460 bytes |
| CFallingGlassPane::Update (71aa10), `colGlass` | 232 | 157 bytes |
| CSkidmarks::Render (720640), `skidColor` | 451 | 475 bytes |

**Try:** keep the `RwRGBA` brace-init and tag the site under #3489 with the DWARF's line and the cost, as #3534 did
(HeatHazeFX's and glass's untagged notes became tags):

```cpp
// FAKEMATCH (#3489): libGTASA's DWARF declares skidColor as a CRGBA (451, as Android's
// CRGBA skidColor(0, 0, 0, 255)); with that form cl calls PC's out-of-line CRGBA::CRGBA and differs (475 bytes)
RwRGBA skidColor = {0, 0, 0, 255};
```

Untried lead (a header change, so count-sensitive): if PC's color.h had the four-byte constructor inline and 7170c0
is a COMDAT copy color.cpp emitted, all four could take the DWARF's form. decompiling.md's HeatHazeFX row has the
`RwRGBA` match itself (#40); this file adds that the DWARF contradicts it at every site measured.
