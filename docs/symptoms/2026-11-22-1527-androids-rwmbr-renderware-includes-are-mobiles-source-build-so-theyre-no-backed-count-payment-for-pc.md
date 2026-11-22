# Android's RWMBR RenderWare includes are mobile's source build, so they're no backed count payment for PC

Family: locals

**Symptom:** a count-fragile unit needs a payment, and its Android file includes headers ours doesn't. Some are
RenderWare's internal SDK headers: Android's Init_overlay.cpp:120-127 includes `bacamera.h`, `baframe.h`,
`baraster.h`, `plcore/bamatrix.h`, `texdb/batexdb.h`, `world/balight.h`, `world/baworld.h` and `world/baworobj.h`
from `../../RWMBR/SDK/`. Six of the eight have a copy in our `src/RenderWare` (`batexdb.h` and `baworld.h` don't).
pay13 (#3812) included those six in Init_overlay.cpp (now its :126-131): +94 symbols in Init_overlay's own stream and
nowhere else, +99 at LoadHandlingData's (5bd830) keys with the rest of the change, +35 mod 64. That paid for glass.h's
and VehicleAnimGroupData.h's DWARF locals
([11-22-1124](2026-11-22-1124-a-local-in-a-header-inline-costs-one-count-symbol-in-every-unit-that-reads-the-header-called-or-not.md))
and Frontend.h's four members
([11-20-1317](2026-11-20-1317-under-the-real-precompiled-header-camera-cpp-is-the-binding-count-fragile-unit-and-a-header-move-it-reads-costs-about-57.md)),
and moved Init_overlay's room from -31..+0 to -19..+29.

**Try:** don't count an RWMBR internal include as backed for PC. PC's SDK (`deps/rw36/RW36/Graphics/rwsdk/include/d3d9`)
ships only the generated public headers. Each internal header is a section of one of them, marked `Automatically
derived from: C:/daily/rwsdk/src/...`: `bacamera.h`, `baframe.h` and `baraster.h` in rwcore.h (:4448, :3876, :1194),
`plcore/bamatrix.h` in rwplcore.h (:3754), and `world/balight.h` and `world/baworobj.h` in rpworld.h (:2105,
:4172). PC's game code links the SDK's prebuilt objects, and no other PC game file includes them. RWMBR is mobile's
build of RenderWare from source, and our `src/RenderWare` headers are our reconstruction for the RenderWare code we
compile, so the 94 symbols are our text's: an invented pad (aud23, #3816, and its comment on #3812). It needs a
FAKEMATCH tag, kept small and last
(pads are allowed only tagged), or a backed payment in its place. On 65ee6d95f Init_overlay.cpp:123-131 still has
pay13's untagged note, left to blk2 (#3403). pay13's rule stands for game headers: an include that a fragile unit's
Android file has and ours lacks can pay a lot in one unit, and Android's include lists have paid before
([11-21-1111](2026-11-21-1111-an-include-added-to-the-header-a-unit-reads-first-pulls-whole-later-headers-ahead-of-its-key-so-androids-includes-can-pay-in-either-direction.md)).
Init_overlay's other Android-only includes (MobileMenu, TouchInterface, WidgetListShop) are mobile's and don't pay.
