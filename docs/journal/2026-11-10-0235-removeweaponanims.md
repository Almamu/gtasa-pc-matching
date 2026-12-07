# CPed::RemoveWeaponAnims (sa_modern#237)

**Done:** `CPed::RemoveWeaponAnims` (`5f0250`) matches, from Android's source. It was waiting for
`CAnimBlendAssociation` (sa_modern#598): the partial test is the header's `IsPartial`, the bitfield read the asm's `shr cl, 4`
needs, where Android's `IsFlagSet(ASSOC_PARTIAL)` would test the byte.

**Left:** the rest of sa_modern#237, as before (KillPedWithCar and the sub_5F13xx inlines).
