# delete of a pool emits its Flush and deleting destructor

Family: classes

**Symptom:** `Game/Core/Pools.cpp`'s chunk has a `sub_` with `Flush`'s body and another with a scalar deleting destructor's for
each of the 17 pools, and nothing calls any of them: `CPools::ShutDown` inlines them all.

**Try:** just `delete ms_pPool` in the source. `cl` then emits `?Flush@?$CPool...` and `??_G?$CPool...` as well as inlining them,
so both can be accepted with no explicit instantiation. The 15 `GetNoOfUsedSpaces` bodies (`sub_550230` and so on) aren't
explained by this: an unused `GetNoOfUsedSpaces()` call in `ShutDown` emits them, but leaves its loop in `ShutDown`, which the
original doesn't have, so they're left in asm.
