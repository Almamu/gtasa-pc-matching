# A defined global with a constructor and destructor breaks the link

Family: tools

**Symptom:** with `CColModel CTempColModels::ms_colModelBBox;` (and the other twelve) defined in `TempColModels.cpp`, `try-func.py`
says `Shutdown` matches and lists `_$E1` to `_$E38` beside it, but after `--accept` `build.py` ends in `link failed`, with both
`section _TEXT_HA VMA [00c9e000,00caebff] overlaps section .bss VMA [008e5000,00c9efff]` and
`TempColModels.cpp:(.text$yd+0x6): undefined reference to '??1CColModel@@QAE@XZ'`. The `_$E` functions are the file's dynamic
initialisers (`.text$yc`, constructor then `atexit`) and destructor thunks (`.text$yd`), which `tools/build.py` neither places
nor discards. The original's copies are asm, at `849470` to `849600` and `856030` to `856100`.

**Try:** leave the definitions out, commented, and keep the declarations in the header, as with `m_vehicleAnimGroups` in
`*a-global-array-with-a-constructor-can-overflow-bss*`. Then a label that isn't Android's fails the name check where it
passed while the global was defined: `?ms_colModelDoor1@CTempColModels@@2VCColModel@@A went to colModel` showed up only after
the definitions went, so run `try-func.py` again after removing them, and rename such labels (`colModel` to
`_ZN14CTempColModels16ms_colModelDoor1E`, `_cutsceneObjColModels` to `_ZN14CTempColModels17ms_colModelCutObjE`).
