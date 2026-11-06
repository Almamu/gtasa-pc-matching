# Stubs keep Android's file order

Family: game

**Symptom:** a run of identical stubs (`ret`, `xor al, al / ret`) with placeholder names and no callers, inside a unit
whose other functions are named. Nothing in the bytes says which is which, and the linker didn't fold them together.

**Try:** compare the order with the unit's file on Android. `Game/Vehicles/cranes.cpp` here is seven stubs at `6f3fc0` to
`6f4020` in exactly the order of Android's `cranes.cpp`: `InitCranes`, `IsThisCarPickedUp`, `UpdateCranes`,
`IsThisCarBeingCarriedByAnyCrane`, `IsThisCarBeingTargettedByAnyCrane`, `Save`, `CranesLoad`. Each one's body fits its
return type (`xor al, al` for the `bool`s, a bare `ret` for the `void`s), the named ones are where the order puts them, and
`dummy_6F4000` is called by `CCarCtrl::PossiblyRemoveVehicle` and `RemoveCarsIfThePoolGetsFull` just where Android's
`carctrl.cpp` calls `IsThisCarBeingTargettedByAnyCrane`. All seven matched under those names. The stub after them,
`sub_6F4030` (`fld dword ptr [ecx + 0Ch] / ret`), has no place in that file, so it stays a placeholder.
