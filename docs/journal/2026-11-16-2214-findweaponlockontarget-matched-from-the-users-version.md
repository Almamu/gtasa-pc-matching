# CPlayerPed::FindWeaponLockOnTarget matched from the user's version

**Done:** 60dc50 `CPlayerPed::FindWeaponLockOnTarget` matches, from a version the user wrote themselves (not copied from
any other source). Every agent pass before it (about 20 dated notes, 93 bytes / 20 masked instructions off at best)
left two register gaps: FindObjectsInRange's five `false`s pushed from esi, and the ped loop's latch slots.

**What it took:** the user's text as written, with three changes for this tree: no `Say(AE_PED_AIM_GUN)` (the PC exe calls
no Say in this function), `m_pEntLockOnTarget != NULL` for `GetWeaponLockOn()` (not declared here; adding it to Ped.h
would touch a shared header), and `EvaluateTarget`'s last argument written out (`false`, no default here). Its `ASSERT`
is left out, and `HALF_PI`/`TWO_PI` are this tree's `HALFPI`/`TWOPI`.

**What differs from the draft, and so is the likely reason:** the locals declared at the top (`fWeaponRange`, `fPedDistance`,
`TargetValue`, `pTargetEntity`, `vec2DPedDistance`, `OrientationOfPed`) and assigned later, the lock-on distance through a
CVector2D's Magnitude, the pad through `GetPadFromPlayer()`, the spray can's search position in a local (`vecSearchPos`),
`pFoundEntity` initialised at its declaration, the ped tests nested as ifs inside one `if (pPed && pPed != this)`, the
cones' second difference a separate block-local, and the ped arm's own `targetPed` copy.

No FAKEMATCH: nothing here is invented to steer the compiler.
