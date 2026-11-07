# A local used in both branches keeps the branches' temporaries out of its slot

Family: locals

**Symptom:** a temporary sits in another temporary's slot instead of a local's: in `CCam::Process_FlyBy` (5b25f0) the
original puts `Front - Source`'s temporary, the `CVector(0, 0, 1)` temporary and `TempRight` in one 12-byte slot, and the
two `CrossProduct` results in the one above it.

**Try:** nothing has matched it yet. What was seen: with `CVector TempRight` at function scope (Android's) and used in both
branches of an `if`/`else if`, `CVector(0, 0, 1)`'s temporary before the `if` shares `TempRight`'s slot, but the subtraction's
temporary inside either branch doesn't, and goes with the `CrossProduct` results. Declaring `TempRight` in each branch,
before its use or at the branch's start, lets the subtraction share with `CVector(0, 0, 1)` but puts the `CrossProduct`
results there too and `TempRight` alone in the slot above. Declaration order, an unused `TempUp`, `TempUp = CrossProduct(...);
Up = TempUp;` (it compiles to the same code as `Up = CrossProduct(...)`) and a dead `TempRight = TempRight;` changed nothing.
