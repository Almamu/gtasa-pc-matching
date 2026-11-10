# A second label for one name breaks other units' drafts

Family: tools

**Symptom:** `build.py --nonmatching` stops at `undefined reference to ?GetWantedLevel@CPlayerPed@@QAEHXZ` in another unit's
draft (Planes.cpp) after your unit's `config/aliases` maps the same decorated name to a different label than another unit's
row does (`_ZN10CPlayerPed14GetWantedLevelEv` against setpieces.csv's `CPed__GetWantedLevel`). A name with two labels is
contested, and then every unit whose code refers to it needs its own row.

**Try:** point your row at the label the other units already use (`grep -rh '<name>' config/aliases`). The name check
still passes when the second label stays beside the old one in the asm (`0041be60` has both), as it does for #47's
`GivePlayerGoodiesWithPickUpMI`.

**Fixed:** a new row from `try-func.py` takes the label the other files' rows give the name when it's at the same
address, and failing that the label with the name in it; it took the map's first before. A row the file already has
stays, and if it's the other label of the same address, the tool warns that the name is contested.
