# A draft's function-scope static needs an alias row by hand

Family: tools

**Symptom:** `build.py --nonmatching` fails with ``undefined reference to `_local_src_Game_Weapons_ProjectileInfo_?A@?GE@??Update@CProjectileInfo@@SAXXZ@4MA'``
for a `static float A` inside a block of the draft `CProjectileInfo::Update`: `--draft` doesn't write a row for it.

**Try:** add the row to the unit's `config/aliases/` file with one more leading underscore than `ld` prints:
`__local_src_Game_Weapons_ProjectileInfo_?A@?GE@??Update@CProjectileInfo@@SAXXZ@4MA,unk_8d6108`. The non-matching build then
linked.
