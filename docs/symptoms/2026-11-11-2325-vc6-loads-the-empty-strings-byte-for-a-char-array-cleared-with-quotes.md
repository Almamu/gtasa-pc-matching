# VC6 loads the empty string's byte for a char array initialised with `""`

Family: data

**Symptom:** a local `RwChar name[32]` is cleared by `mov byte ptr [esp + n], 0` and then `rep stosd` / `stosw` / `stosb`
for the other 31 bytes in the original, and VC6 gives `mov cl, byte ptr [??_C@...]` (the byte of a `""` literal) and
stores that instead, shifting the registers after it. cl 13 gave the original's code from `= ""`. Seen in
`_rpMatFXTextureMaskCreate` (810830, 133 bytes off) and `RpMatFXMaterialSetBumpMapTexture` (812160, 232 bytes off).

**Try:** `RwChar newName[rwTEXTUREBASENAMELENGTH] = { 0 };`. Both matched under VC6.
