# A product of two locals and a member multiplies the locals first

Family: floats

**Symptom:** a three-factor product comes out with its factors in another order: `CCoronas::Render` (`6faec0`) has `fld
ScaleY; fmul [edi - 0x24] (Size); fmul FogEffect`, where Android's `aCoronas[Index].Size * ScaleY * FogEffect` gives `fld
ScaleY; fmul FogEffect; fmul Size`. `ScaleY * aCoronas[Index].Size * FogEffect` comes out the same way: `cl` multiplies the
two stack locals together before the member read through a pointer, whatever the order in the source.
`FogEffect * (Size * ScaleY)` gave FogEffect, Size, ScaleY, and `Size * FogEffect * ScaleY` didn't match either.

**Try:** brackets that put the member with the local that comes last: `ScaleY * (aCoronas[Index].Size * FogEffect)` matched.
It's a FAKEMATCH (#732) until a natural form turns up.
