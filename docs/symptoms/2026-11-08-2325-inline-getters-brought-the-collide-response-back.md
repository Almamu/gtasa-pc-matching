# Inline getters brought the fragile collide-response function back

Family: tools

**Symptom:** after one more plain member declaration in `Weapon.h` (`CWeapon::FireProjectile`), the full build ends in
the 4 bytes at `4c27d4` (`CEventHandler::ComputePotentialPedCollideResponse`), as in
[the earlier file](2026-11-08-2142-fragile-collide-response-flips-with-any-shared-declaration.md).

**Try:** test header variants without full builds: copy `deps/compact/gta_sa_compact.exe` over `build/gta_sa.exe` and
`try-func` `src/Game/EventHandler/EventHandler.cpp 4c2610` (under a second each). With `FireProjectile` declared, one or
two of Android's inline getters still flipped it, while three (`GetWeaponState`, `GetWeaponAmmoInClip` and
`GetFirstPersonWeaponMode`) brought it back. So did five of Android's plain declarations, but those functions may not
exist on PC. Adding `CWeaponInfo::GetWeaponDamage` after that didn't flip it again (#39 part 3).
