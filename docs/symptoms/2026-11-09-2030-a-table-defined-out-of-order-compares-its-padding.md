# A table defined out of the binary's order compares its padding

Family: data

**Symptom:** a function's bytes match, but the comparison says `data at 8c89f8 differs: 220000002f00... against
220000002f00...`, with the 16 bytes shown the same. `CAEPoliceScannerAudioEntity::AddAudioEvent` (`4e71e0`, #127) reads
Android's `gnPlayerVehicleTypeLookup` (46 shorts, 92 bytes), which Android's source defines before `gnPlayerVehicleColourLookup`
and `gbColouredVehicleTypeLookup`. `cl` put the colour table 96 bytes after it, so the type table's compared extent took in
4 bytes of padding, which in the binary are the first bytes of `gbColouredVehicleTypeLookup` (all `01`).

**Try:** define the tables in the order the binary has them (here type, coloured, colour), so that what follows each one is
the same table as in the binary and nothing is compared that isn't its own. The same function had a reference to
`unk_8c819c`, a label inside `gszCrimeAreaNameLookup`'s first entry (`aAldea + 4`, the high half of an 8-byte compare),
which failed as `went to aAldea` while the table was only declared `extern`; defining it with its values let it pass.
