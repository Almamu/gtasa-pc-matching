# RenderWare's compiler copies st(0) before storing it

Family: floats

**Symptom:** the original keeps a value on the FPU stack and stores a copy of it with `fld st(0)` and `fstp dword ptr [esp + 4]`,
where `cl` does the same with one `fst dword ptr [esp + 4]`, two bytes shorter. Seen in the `x > 0.5` branch of the SDK's
`RwIEEEACosfMacro`, in `RpLightGetConeAngle` (`rwSqrtMacro(&s, z); df = s;` and the union that reads `df`'s bits). The SDK's
`balight.obj` in `rpworld.lib` (48 build 9044) has the game's bytes.

**Try:** nothing found: it's the 9044 compiler's. The function stays a draft (#345). Giving the macro a local for its argument
(`RwReal cosAngle = -light->minusCosAngle;`) is what made the rest match, as with the expression `cl` reads the member again
each time, while the original keeps it in the argument's slot.
