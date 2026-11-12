# Steam's re-release has other source for some functions

Family: tools

**Symptom:** a rewritten function's VC10 side differs from Steam's in what it does, not how: a call, a test or a
library function that 1.0's bytes don't have anywhere. `CGenericGameStorage::GenericSave` (5d13e0, Steam's 5ece00) has
two calls more in its block switch, one case calling a function, testing its bool and calling another, and a case
that's empty in 1.0 calling one. `CPedGeometryAnalyser::GetIsLineOfSightClear` (5f5a30, Steam's 610fd0) compares
`fabs` of the plane's dot product with 0.001 (`fld st(0)` / `fabs`), where 1.0 compares the dot product itself.

**Try:** nothing: those functions can't be dual, as the 2014 rebuild's source for them isn't 1.0's. Check for this
before working a VC10 diff: line up the calls and tests of Steam's function against the compact exe's asm, and if
Steam has one 1.0 hasn't, say so in the draft's comment and leave its VC10 side.
