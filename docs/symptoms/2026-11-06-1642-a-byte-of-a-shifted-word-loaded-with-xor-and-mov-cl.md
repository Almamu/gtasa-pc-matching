# A byte of a shifted word loaded with xor and mov cl

Family: locals

**Symptom:** the original passes a field's third byte with `xor ecx, ecx` and `mov cl, byte ptr [esp + 02Ah]`, where ours has
`mov ecx, dword ptr [esp + 028h]` and `shr ecx, 010h`. Seen in `RpLightStreamRead`'s `RpLightCreate(lite.typeAndFlags >> 16)`,
as Android writes it.

**Try:** mask it after the shift: `(lite.typeAndFlags >> 16) & 0xff` gets the byte load (#345). The light's subtype is an
`RwUInt8`, so the mask loses nothing.
