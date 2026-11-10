# An alias to an address's second label breaks the non-matching link

Family: tools

**Symptom:** after `--accept`, `build.py` matches and `try-func.py --all` passes, but `build.py --nonmatching --link-only`
fails with `undefined reference to '?GetWantedLevel@CPlayerPed@@QAEHXZ'` from other files' drafts (carctrl.cpp,
Planes.cpp). The accept had written `?GetWantedLevel@CPlayerPed@@QAEHXZ,_ZN10CPlayerPed14GetWantedLevelEv` to carai.csv,
where three other files map the same name to `CPed__GetWantedLevel`, the other label at 41be60.

**Try:** `grep -rh '<name>,' config/aliases | sort | uniq -c` after an accept, and give the new row the label the other
files use. That linked (#24, `CCarAI::AddPoliceCarOccupants`).

**Fixed:** a new row from `try-func.py` takes the label the other files' rows give the name when it's at the same
address, and failing that the label with the name in it; it took the map's first before. A row the file already has
stays, and if it's the other label of the same address, the tool warns that the name is contested.
