# _TEXT_HA overlaps .bss after adding a global

Family: tools

**Symptom:** the link fails with `section _TEXT_HA VMA [00c9e000,00caebff] overlaps section .bss VMA [008e5000,00c9efff]`.
`.bss` starts 0x1000 late, and in `build/obj/gta_sa.map` a `.CRT$XCU` from a source object comes straight after the last of
`.data`. A global whose class has a constructor or destructor in `src/` got a dynamic initialiser, and this section has
nowhere of its own to go. `try-func.py --all` still ends in `0 failed`, and `sha256sum` reads the old executable, so only
`build.py`'s last line shows it.

**Try:** leave the empty constructor and destructor out of the header while nothing needs them, as for `aWeaponInfo[80]` in
`WeaponInfo.cpp`. The original's own initialiser for it is still in asm, `WeaponInfo_Init` at 855e10.
