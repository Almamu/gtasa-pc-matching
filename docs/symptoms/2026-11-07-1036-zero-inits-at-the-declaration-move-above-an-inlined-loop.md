# Zero-inits at the declaration move above an inlined loop

Family: order

**Symptom:** A function starts with an inlined search loop and an early return, then runs a second loop whose counter and
flag start at 0. The original zeroes the second loop's registers only after the first loop (`xor al, al` / `xor cl, cl` /
`or edx, -1` after its `jb`), reusing the first loop's counter register. Ours zeroes them in the prologue, before the
first loop (`xor cl, cl` / `xor dl, dl` / `push edi`), so it needs a third register and every instruction after differs.
Seen in `CTheScripts::AddToSuppressedCarModelArray` (46b1a0) and `AddToVehicleModelsBlockedByScript` (46b200), where
Android has `UInt8 loop = 0; Bool8 bFound = false;` above `if (HasCarModelBeenSuppressed(NewCarModel)) return;`.

**Try:** Declare them without initialisers and assign them after the early return (`loop = 0; bFound = false;`): both
matched with nothing else changed. This is the reverse of the `#144` and `FxInterpInfoFloat_c::GetVal` rows, where moving
the initialiser up to the declaration was what matched.
