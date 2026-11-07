# A reference to a draft gets no alias

Family: tools

**Symptom:** `try-func.py --accept` takes a function, and `build.py` then ends in `link failed` with `undefined reference to
'RwStreamOpen'`. `CTxdStore::LoadTxd` calls `RwStreamOpen`, a draft of `bastream.c` with its label in `config/labels/`.

**Try:** Add the alias by hand, `_RwStreamOpen,_Z12RwStreamOpen12RwStreamType18RwStreamAccessTypePKv`, in the source's file in
`config/aliases/`. `--accept` wrote none, as the map only has `__placed_` there, which `try-func.py` skips, so it knows no name.
The asm's copy is still what the matching build links.
