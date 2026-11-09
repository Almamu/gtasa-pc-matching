# An accepted call to `_max` can link to the wrong address

Family: tools

**Symptom:** `try-func.py --accept` of `CAEGlobalWeaponAudioEntity::ServiceAmbientGunFire` (`4df210`, #121) said
`matches` and wrote `?Min@CMaths@@SAMMM@Z,max` to the file's `config/aliases/`, as its listing showed the call going to
`404330 max`. The build then didn't match by 4 bytes: the call at `4df41f` went to `8d322c` instead of `404330`, whose label
in `asm/text/00404330_max.asm` is `_max` (with `_ZN6CMaths3MinEff` at the same address).

**Try:** change the row to `?Min@CMaths@@SAMMM@Z,_ZN6CMaths3MinEff`, as 11 other files have it (7 more have `_max`, which
works too). The build matched with it. Check the build after accepting anything that calls `CMaths::Min`.
