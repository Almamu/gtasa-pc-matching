# Link order within a folder is ASCII, capitals first

Family: tools

**Symptom:** the static initialisers and `.bss` don't follow a case-blind alphabetical order of a folder's files:
pedplacement's block (`8519b0`) comes after Population's, boat's after WaterLevel's, `handy`'s and `lights`' data after
VisibilityPlugins', and TaskTypes' block between TaskThreatResponse's and cover's. `functions.csv`'s unit order puts some
files elsewhere entirely (Ped.cpp, cargen.cpp), since a unit's first function isn't always where its object starts.

**Try:** within a folder the objects are linked in plain ASCII order of their names, so every name starting with a capital
comes before every lowercase one: `PlayerPed`, `PopCycle`, `Population`, then `pedplacement`; `Transmission`, `Vehicle`,
`WaterLevel`, then `boat`, `cargen`, `cranes`, `door`, `handlingMgr`, `train`; `VisibilityPlugins`, `handy`, `lights`.
Use it to name the file between two placed neighbours, never on its own. Android's folders hold files PC doesn't have a
unit for (PedRoutes, TaskCounter, pager, lightning), and a block can fall where one of them would be.
