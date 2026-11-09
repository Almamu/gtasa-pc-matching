# Callees defined in the file keep an address-taken local in registers

Family: calls

**Symptom:** a local whose fields' addresses go to a call (`CreateDeadPedPickupCoors(&PickUpCoors.x, &PickUpCoors.y,
&PickUpCoors.z)`) is loaded into callee-saved registers once and reused across later calls by value, with `this` and the
loop counter spilled to the stack to make room, where `cl` reloads the fields from memory after every call. Seen in
`CPed::CreateDeadPedWeaponPickups` (`4591d0`, #47): `edi`/`ebx`/`ebp` hold the coordinates for both `TryToMerge_WeaponType`
and `GenerateNewOne_WeaponType`.

**Try:** define the callee, and what it calls with those pointers, in the same file above the caller. The function matched,
with no change to its own text, once `CPickups::CreatePickupCoorsCloseToCoors` (which `CreateDeadPedPickupCoors` hands the
pointers to) was written in pickups.cpp, even as a draft kept compiled outside `#ifdef NONMATCHING`: `cl` then knows the
addresses don't escape. Copying through a second local, `float` locals and scoped declarations all failed before that. Another side of `2026-11-09-0633-a-same-file-callee-keeps-an-x87-value-across-the-call.md` and
`2026-11-08-1831-a-same-file-callee-that-only-reads-keeps-a-pointer-live`.
