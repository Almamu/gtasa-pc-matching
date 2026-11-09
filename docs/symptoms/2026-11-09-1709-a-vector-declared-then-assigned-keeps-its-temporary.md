# A vector declared and then assigned keeps the operator's temporary

Family: locals

**Symptom:** the frame is 12 bytes bigger than yours, and the original copies a `CVector` operator's result (an out-of-line
`operator*`, `CVector__Scale_0`, or an inlined `operator-`) from a temporary into the local with three `mov`s, where yours
builds it in the local directly. Seen in `CVehicle::GetPlaneWeaponFiringStatus` (`6e3440`, the Hydra's flare offset) and
`CVehicle::InflictDamage` (`6d7c90`, the petrol cap's world position and distance).

**Try:** declare the local and assign it on the next line, `CVector vecOffset; vecOffset = GetMatrix().GetForward() * -2.5f;`.
Android's `CVector vecOffset = ... ;` constructs in place. Both functions matched with it (two such locals in
`InflictDamage`), and `CVector v(expr)` was no better than the `=` form.
