# A file's data-table strings come before its header constants in .rdata, its code's literals after

Family: data

**Symptom:** placing #383's header-constant blocks by "the `.rdata` right after a block's `0.005f`/`3.6f`/`50.0f` is its
file's" (#1180) goes wrong next to files with initialised tables of strings. VehicleModelInfo.cpp's `_componentListBmx`
strings (`pedal_l`, `chainset`, ... referenced from `.data`) sit right after the constants of `84bd30`, and its own block
is `84bd50`, after them. PedModelInfo.cpp's `m_pColNodeInfos` names (`Slowerlegr`...) sit between `84bd10`'s and
`84bd30`'s constants, so `84bd30` is PedModelInfo's, not `84bd10`. Radar.cpp's `aRadar_spray`... (also referenced from
`.data`) sit between MenuSystem's literal and Radar's own block. Vtables, `__real@` literals, strings used in code and
`const` scalars (Events.cpp's `CEventVehicleCollision::ms_fDamageThresholdSpeed`) all come after a file's constants.

**Try:** before using a string after (or before) a block's constants as evidence, check where it's referenced: `grep -lw
<label> asm/data/*.asm`. A string referenced from `.data` belongs to the file whose constants come after it. An item used by
code belongs to the file whose constants come before it. That item can also be the next file's, when the block's own file
has no `.rdata` of its own, so the `.bss` on both sides has to agree before the block is placed.
