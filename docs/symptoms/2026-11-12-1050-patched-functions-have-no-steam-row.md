# Patched rewritten functions have no Steam row

Family: tools

**Symptom:** `tools/dual.py` on a draft SecuROM touched says `config/steam.csv has no Steam address for <address>, other
than for references`. That's every rewritten function still a draft or in asm in units `Game/N*` onwards (Peds, Task,
Vehicles, Renderer, Weapons, SaveLoad, train.cpp, the D3DX libjpeg functions), 40 of them on 2026-11-12, all but
`6af420` (`CAutomobile::PlaceOnRoadProperly`, a `light` row, which `dual.py` never compares). They're all `patched` in
`config/rewritten.csv`, one instruction turned into a jump to a stub, and the function rows of `config/steam.csv` were
only made for the `moved` ones ([steam.md](../steam.md)).

**Try:** nothing in `src/` can make these dual: each needs a function row in `config/steam.csv`, with a confidence, from
the whole-exe matcher steam.md describes. Until then the only route for them is `--equivalent`, where the patched
instruction is the only difference.

**Fixed (2026-11-12, st1):** the 90 patched functions that were drafts or asm that day have function rows now, 63
`certain` and 27 `likely` ([steam.md](../steam.md#the-patched-rows)), so `dual.py` reads them. A patched function that
becomes a draft later still needs a row made the same way.
