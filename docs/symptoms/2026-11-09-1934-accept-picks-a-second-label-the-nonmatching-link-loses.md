# Accept picks a second label the nonmatching link loses

Family: tools

**Symptom:** after `try-func.py --accept` took `CPedToPlayerConversations::Update` (`43b0f0`, #33), `build.py` still matched. `build.py --nonmatching` failed with `undefined reference to ?GetWantedLevel@CPlayerPed@@QAEHXZ` from `Planes.cpp`. The accept had aliased that symbol to `_ZN10CPlayerPed14GetWantedLevelEv`, the second of two labels on `0041be60_CPed__GetWantedLevel.asm`. Other files alias it to the first, `CPed__GetWantedLevel`.

**Try:** point the alias at the same label the other files use (`grep -rn '<symbol>' config/aliases`). With that, both builds linked.
