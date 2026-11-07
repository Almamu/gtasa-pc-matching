# A flag Android tests once still scopes the locals after it

Family: locals

**Symptom:** a vector in one branch shares its stack slot with the wrong later local (`[esp+1c]`, where the original reuses
`[esp+28]`), and the original jumps straight from each branch to the shared code, with no flag in sight.

**Try:** keep Android's flag and its block: `bool bFireWaterCannon = false;`, set in each branch, then
`if (bFireWaterCannon) { CVector Offset, XFormed, Speed; ... }`. `cl` threads the jumps through the flag and drops it, but the
block's scope decides which slots its vectors share with the branches' (`CAutomobile::FireTruckControl`, 729b60, #313).
Returning early from each branch instead, with the vectors at function scope, left only that slot wrong, and reordering the
declarations didn't change it.
