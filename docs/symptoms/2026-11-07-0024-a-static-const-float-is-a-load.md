# A static const float isn't folded

Family: data

**Symptom:** the original loads a round constant from a per-file run of read-only data (`fdiv [unk_872348]`, 1000.0f,
between 50.0f and 0.005f, after `door.cpp`'s and before `CTrain`'s vtable) rather than from the pool of `__real`
constants, and doesn't turn the division into a multiply. Constants worked out from such a value (`1.0f / (50.0f *
50.0f)`) are set at startup by static initializers instead (`sub_854350`).

**Try:** a `static const float` in the file: `static const float GAME_AIR_RESISTANCE_MASS = 1000.0f;` stays a load from
its own `.rdata` (aliased to `unk_872348`) in `ConvertDataToGameUnits` (#290), as `cl` 13 doesn't fold `const float`s. They
were most likely in `handlingMgr.h`, so each file including it has its own copies: the same values sit again just before `CTrain`'s vtable, and `CTrain::CTrain` loads its 1000.0f from `872364`.
