# A function's static guard words renumber when a header gains initialisers

Family: tools

**Symptom:** after adding dynamic initialisers to a shared header (#383's `MIN_HORIZONTAL_ACCEL` in Camera.h and five
`const float`s in handlingMgr.h), `build.py` stops linking with `undefined reference to
_local_src_Game_Renderer_weather_?$S18@?4??UpdateInTunnelness@CWeather@@SAXXZ@4IA`, where the alias row says `$S6`. `cl`
numbers a function's `static` guard word (`?$S<n>@<scope>`) with the same counter as its `_$E<n>` initialisers, two per
`const float` initialiser above it: weather.cpp's `$S6` became `$S18` (six initialisers), PC_PlantsMgr's `$S10` became
`$S12` (Camera.h's one), Floater's `$S1` became `$S11` (handlingMgr.h's five). Only matched code's references fail the
link; a draft's go silently to its own copy, so `--nonmatching` still links with stale rows.

**Try:** re-point every `__local_<unit>_?$S<n>@<scope>` row of the units that include the header at the number the
objects now give the same `@<scope>` suffix, in `build/src/<unit>.obj` and `build/src-nonmatching/<unit>.obj` (drafts add
numbers, so the two can differ: Camera.cpp's `CalculateGroundHeight` guard is `$S19` in one and `$S22` in the other, and
both rows are needed). #383's pilot did it for 24 alias files after one `build.py` and one `build.py --nonmatching` (the
link failure doesn't stop the objects being built). A key for guard words, as `_$E[global]` is for initialisers, would make
this unnecessary.
