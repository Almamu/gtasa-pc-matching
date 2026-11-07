# An inline that calls its callers is only inlined once it's been compiled

Family: calls

`CCheat::ClearVehiclePopulationCheats` calls `BeachPartyCheat`, `FunhouseCheat` and `CountrysideInvasionCheat`, each of which
calls it. In `C2LOG:` the calls that ended up as calls show `go=1 cost78=0 early=-1`, and the ones that inlined `cost78=107
early=-85`, so what decides is whether the body has been compiled yet, not its score. Being defined in the class rather
than in the file made `CountrysideInvasionCheat` go the original's way, with Android's function order. A definition in the file
next to `VehicleSkillsCheat`, where the original's address has it, gave a call there instead.

**Unconfirmed**: what orders them. `AllCarsAreShitCheat` still inlines it where the original calls it, whether it's placed
before `BeachPartyCheat` or after it.
