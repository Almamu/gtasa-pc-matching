# A global array with a constructor can push `.bss` into `_TEXT_HA`

Family: tools

**Symptom:** `tools/build.py` ends in `link failed`, with `section _TEXT_HA VMA [00c9e000,00caebff] overlaps section .bss VMA
[008e5000,00c9efff]`, right after accepting functions from a file that defines `CVehicleAnimGroup
CVehicleAnimGroupData::m_vehicleAnimGroups[30];`. `try-func.py` had said they match, and no function in the file used the
array, so `--accept` had no alias for it.

**Try:** leave the definition out while nothing accepted in the file refers to it, and keep the declaration in the header. Its
static initializers are in `Game/Static initializers`, in asm, so nothing is lost. A `--link-only` right after switching to
a newer `main` is a different failure (`undefined symbol`, as the objects are from the old asm), which a full build fixes.

Any definition that needs a static initializer does the same, as its `.text$yc` and `.CRT$XCU` sections aren't placed:
`static const float GAME_ACCELERATION_CONST = 1.0f / (unk_872344 * unk_872344);` in `handlingMgr.cpp` (#290) failed the
link the same way, and `cHandlingDataMgr mod_HandlingManager;` would too. That one's there as a `static float` with no
initializer (#608).
