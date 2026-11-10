# AllCarsAreShitCheat and AllCarsAreGreatCheat match

The two cheat.cpp drafts (4394b0, 4394e0) inlined `ClearVehiclePopulationCheats`, which the original calls. The logging
compiler showed why: `early=-85`, from the constant argument folding the callee's tests. Passing the cheat through a
local keeps the call and still pushes the constant, and both match; FAKEMATCH #1517
([symptom](../symptoms/2026-11-10-1353-a-constant-argument-makes-a-call-inline.md)).

Tried first, from the draft's comment: defining `ClearVehiclePopulationCheats` out of line in cheat.cpp after
`VehicleSkillsCheat`, where its address puts it. The two still inlined it, and `CountrysideInvasionCheat`, defined above
it in our file, stopped inlining it, so that went back. The logging compiler's order also shows cl compiles a callee in the
middle of its caller (BeachPartyCheat, then ClearVehiclePopulationCheats, then FunhouseCheat and
CountrysideInvasionCheat, the cycle through it), not in plain source order.
