# Dead stores come back when a local's address goes to code cl only drops later

Family: locals

**Symptom:** the original copies values into stack locals and never reads them, where cl drops every copy, as in
`CWorld::TestForBuildingsOnTopOfEachOther(CPtrList &)` (563950, #174,
[2026-11-07-1819](2026-11-07-1819-dead-copies-the-original-keeps.md)).

**Try:** an empty `if` or an empty inline doesn't bring them back, because cl sees nothing reads the values. Passing
the locals to a real call inside a branch that's only known to be dead after optimisation does: with `bool bDebug =
false;` and `if (bDebug) CDebug::DebugLine3D(posn, posn2, 0, 0);`, both positions are stored again (0x2e bytes
become 0x77, against 0x80), though the call and the test are gone. Two address-taken locals in nested scopes keep slots
of their own. They share one only when they're one variable assigned twice. 563950 is still a draft, as nothing
anyone would write gives the rest, but this is how to test whether a store the original keeps goes with something
whose address was taken.
