# A member store after an address-taken local reloads it

Family: order

**Symptom:** the original stores a float local with `fst [esp + 30h]` and goes on with the value on the x87 stack, where
ours has `fstp [esp + 30h]` and `fld [esp + 30h]`, with a member store (`mov [edi + 0C0h], 0`) between. The local's address
is passed to a call elsewhere in the function. Seen in `CCam::Process_FollowPed_SA` (`522d40`, #26): `StickBetaOffset`
goes by reference to `GetCameraStickModifier`.

**Try:** put the member store after the use: `StickBetaOffset = ...; Beta += StickBetaOffset; BetaSpeed = 0.0f;`. `cl`
still schedules the member store first, but no longer reloads the local, as it does when the store is written between
(`BetaSpeed = 0.0f;` before `Beta +=` can alias an address-taken local, as far as `cl` knows).
