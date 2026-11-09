# A float literal aliased to its own label in one unit breaks other units' drafts

Family: tools

**Symptom:** after accepting `CVehicle::ApplyBoatWaterResistance` (`6d2740`), whose `30.0f` is a separate constant at
`871ddc`, `--accept` wrote `__real@41f00000,unk_871ddc` to `config/aliases/Game/Vehicles/Vehicle.csv`, while ten other
units alias the same literal to `unk_858ca4`. The matching build still ended in `matches`, but `build.py --nonmatching`
failed with `undefined reference to _real@41f00000` in drafts of `train.cpp` (`CTrain::ProcessControl`) and
`occlusion.cpp` that had linked before. Taking the row out fixed their link.

**Try:** when a literal lives at an address of its own rather than the shared one other units use, write it as a named
constant: `static const float fSeaPlaneWaterResistance = 30.0f;` (Android's `TweakFloat`) was not folded here, compiled
to `__local_..._fSeaPlaneWaterResistance`, matched, and its alias row clashes with nobody. After an `--accept`, compare any
new `__real@` rows with the labels other units' files give the same name.
