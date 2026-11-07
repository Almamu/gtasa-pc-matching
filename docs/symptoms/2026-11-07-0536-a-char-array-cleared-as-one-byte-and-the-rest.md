# A name buffer cleared as one byte and the rest is an initialised array

Family: data

**Symptom:** the original stores one zero byte at the start of a local array, then zeroes the remaining 31 with
`rep stosd` (7), `stosw` and `stosb`, starting one byte in. `_rpMatFXTextureMaskCreate` (`810830`, #381) does it to the
bumped texture's name, where Android's `GenBumpedTextureName` memsets it instead, which cl turns into 8 `stosd`.

**Try:** `RwChar newName[rwTEXTUREBASENAMELENGTH] = "";` in the caller, and no `memset` in the helper. It matched.
