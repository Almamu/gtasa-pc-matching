# A .HOODLUM jump at a function's start doesn't mean its bytes moved

Family: tools

**Symptom:** `cmpexe.py` shows the cracked exe replacing a draft's first bytes with a `jmp` into .HOODLUM, which looks
like the reason the draft can't match. `CStreaming::HasVehicleUpgradeLoaded` (407820) and `IsVeryBusy` (4076a0) both
start with that jump, and both matched from source (`bLoaded = HasModelLoaded(other);` falling through to `return
bLoaded;`, and the `? TRUE : FALSE` above).

**Try:** treat the jump as a hint only, and look at the instruction that differs: a swapped base and index, a 2-3 byte
`lea` pad, junk after `ret` or a `38` where cl writes `3a` stayed unexplained in RemoveCurrentZonesModels,
StreamPedsIntoRandomSlots, StreamCopModels and StreamOneNewCar, while a whole different instruction usually has a source.
