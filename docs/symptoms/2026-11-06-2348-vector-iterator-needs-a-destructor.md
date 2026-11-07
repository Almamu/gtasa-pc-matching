# A global array's destructor only shows once the class declares one

Family: classes

**Symptom:** a file's list has `??_H@YGXPAXIHP6EPAX0@Z@Z` and the class's `??0`, but no `??1`, while the original hands a destructor to `__vector_constructor` (`WeaponInfo_Init` gives it `CWeaponInfo_dtor`).

**Try:** declare `~CWeaponInfo() {}` as well: the empty destructor is emitted and matches (743c40). But the definition then adds a `.text$yd` exit function next to `.text$yc`, and `ld` stopped with `section _TEXT_HA ... overlaps section .bss`, so the destructor stays in asm until such definitions link. The implicit constructor links as it is.
