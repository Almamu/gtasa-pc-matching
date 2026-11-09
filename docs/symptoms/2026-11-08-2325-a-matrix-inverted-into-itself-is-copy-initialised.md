# A matrix inverted into its own storage is copy-initialised

Family: classes

**Symptom:** the original calls `Invert(const CMatrix &, CMatrix &)` with the address of an uninitialised local as the
output, then `CMatrix::CMatrix(const CMatrix &)` on that same local with the result (`lea ecx, [esp + 78h]; push ecx;
push eax; call Invert; push eax; lea ecx, [esp + 7Ch]; call ??0CMatrix`), and marks the local constructed only after the
copy. Android writes it `CMatrix matBA(Invert(matA, matBA));`, which cl 13 rejects (`C2065: 'matBA' : undeclared
identifier`).

**Try:** `CMatrix matBA = Invert(matA, matBA);` compiles and gives those bytes (`CWeapon::CheckForShootingVehicleOccupant`,
`73f480`, #39).
