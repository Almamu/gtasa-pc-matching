# --accept can drop a label's leading underscore

Family: tools

**Symptom:** after `try-func.py --accept` of a function that matched, `build.py` reports a few bytes off in it, at a
`call`. The accept had written `?Min@CMaths@@SAMMM@Z,max` to `config/aliases/`, while the asm's label at `404330` is
`_max` (with `_ZN6CMaths3MinEff` at the same address), and the link bound the call somewhere else without an error
(`CWorld::TriggerExplosionSectorList`, `567750`).

**Try:** read every new alias row against the asm's `public` names, and use one that exists there: other files already
had `?Min@CMaths@@SAMMM@Z,_ZN6CMaths3MinEff`, and with that row the build matched.

**Fixed:** `try-func.py` took `max` for the label as `max` is an asm label too, the float at `8d322c`, and the map
shows `_max` as `max`. It now asks the asm file the address is in, and a new row takes the label the other files use,
`_ZN6CMaths3MinEff` (the journal's 2026-11-10-1110).
