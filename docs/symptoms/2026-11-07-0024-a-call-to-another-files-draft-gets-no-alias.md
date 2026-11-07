# A call to another file's draft gets no alias

Family: tools

**Symptom:** after accepting a function that calls a draft of another file, `build.py` fails with `undefined reference to
'?InitGearRatios@cTransmission@@QAEXXZ'` (a draft in `Transmission.cpp`), from `ConvertDataToGameUnits` (#290).

**Try:** add the row by hand to your file in `config/aliases/` (`?InitGearRatios@cTransmission@@QAEXXZ,_ZN13cTransmission14InitGearRatiosEv`).
`--accept` takes any function in `config/matched/` for compiled, drafts too, so it writes no alias for it, though the
matching build doesn't have it.
