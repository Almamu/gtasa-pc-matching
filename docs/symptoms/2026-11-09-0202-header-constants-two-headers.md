# The header constants' initialisers come from two headers, and each block goes to the file whose .bss it writes

Family: data

**Symptom:** #383's repeated six-function block (`MIN_HORIZONTAL_ACCEL = MAX_HORIZ_MOUSE_ACCEL / 16`, then `1/50`,
`100/3.6`, `GAME_ACCELERATION_CONST`, `G_fGravity`, `GAME_VELOCITY_CONST`) isn't one header: 285 files have the first and
230 the other five, and in three files the five come first. handlingMgr.cpp has the five at `854310`-`854390`, then
`MIN_HORIZONTAL_ACCEL` at `8543b0`, then its own `mod_HandlingManager` at `8543d0`; another file does the same at
`84ca90`-`84cb30`, and one (`853c60`-`853ce0`) has the five alone. So the first is Camera.h's (Android's DWARF has it at
camera.h:59) and the five are handlingMgr.h's (DWARF handlingMgr.h:27-44 for three of them). Each file keeps its own
`.rdata` copies of `0.005f`, `3.6f` and `50.0f`; handlingMgr.cpp's are `3.6f`, `50.0f`, `GAME_AIR_RESISTANCE_MASS`'s
`1000.0f`, then `0.005f`.

**Try:** `const float MIN_HORIZONTAL_ACCEL = MAX_HORIZ_MOUSE_ACCEL / 16.0f;` in Camera.h and the five, from
`HEADER_CONST_50`/`HEADER_CONST_3_6` placeholders, in handlingMgr.h compile to the asm's bytes in every file (#383's pilot,
154 accepted with no other function changing). Which file a block belongs to isn't in the code, as all are alike: take the
`.bss` address its `fstp`s write and check that the unit's own defined data brackets it (data symbols the unit's object
defines, through its `config/aliases` rows: TimeCycle's sit between `m_bExtraColourOn` and `m_CurrentColours`), or that the
initialisers right after it in `.text$yc` build the unit's own globals (gamelogic's `SavedWeaponSlots`, garages'
`aGarages`). Neighbouring named labels alone mislead: the block at `84a480` sits between `CReplay::Mode` and
`CReplay::PlayerInfo`, which is replay.cpp, not player.cpp. A file whose source doesn't include the right header needs
the include (handlingMgr.cpp now includes Camera.h after handlingMgr.h, as its order shows).
