# handlingMgr.h's `3.6f` comes before its `50.0f`, which a file whose block is followed by padding checks

Family: data

**Symptom:** AEVehicleAudioEntity.cpp's `MIN_HORIZONTAL_ACCEL` initialiser (`84cd70`) compiles to the asm's bytes, but
`try-func` refuses it with `data at 860ae0 differs: 0ad7a33b00000000 against 0ad7a33b66666640`, the padding case of
docs/symptoms/2026-11-09-0502-*. Moving `#include "../Core/Camera.h"` ahead of `AEVehicleAudioEntity.h` (which brings
handlingMgr.h) put the `0.005f` first, as the original's initialiser order (`84cd70`, then handlingMgr.h's five at
`84cd90`) says, but only moved the message on: `data at 860ae4 differs: 6666664000000000 against 6666664000004842`. `cl`
lays a file's `.rdata` constants out in definition order, and handlingMgr.h defined `HEADER_CONST_50` before
`HEADER_CONST_3_6`, so the object had `0.005, 50, 3.6`, then 4 bytes of padding before the 8-aligned
`gVehicleAudioSettings`. Every file in the original has `3.6` before `50` (`85f094`/`85f098` in AECollisionAudioEntity.cpp,
handlingMgr.cpp's own `3.6, 50, 1000, 0.005`); in files where the last constant isn't followed by padding the data check
can't see the order, since it compares each symbol on its own.

**Try:** handlingMgr.h now defines `HEADER_CONST_3_6` before `HEADER_CONST_50`. With that and Camera.h first, `84cd70`
accepted, and the full build still matched with no other change (no initialiser was added, so no guard renumbered).
