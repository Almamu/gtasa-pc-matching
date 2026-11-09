# Enumerators added to a shared header can flip another unit's stack slots

Family: tools

**Symptom:** after merging #1200 (four `AssocGroupId` enumerators added to `src/Game/Animation/AnimManager.h`), the full
build differed by 4 bytes in `CTrain::AddNearbyPedAsRandomPassenger` (`6f8170`, train.cpp): two locals at `[esp+2Ch]` and
`[esp+34h]` swapped slots. `try-func` on that function said `matches`, as it compared against the failed build. With the
compact exe copied over `build/gta_sa.exe` it differed. Any one, two or three of the four enumerators matched, and all four
didn't; adding two more (`ANIM_STD_TURN_L`, `ANIM_STD_TURN_R` to `AnimationId`) matched again. So it's the number of new
names, not which ones or where in the enum (moving the four to the end of the enum didn't help).

**Try:** after any header change, run the full `build.py`, map a differing file offset to a function (`.text` VA = offset +
0x400000 here), and test that function against the original with the compact-exe trick. The same family as 4c27d4's
`CEventHandler::ComputePotentialPedCollideResponse`: watch `6f8170` too when an enum or header that train.cpp includes
(through Ped.h) grows.
