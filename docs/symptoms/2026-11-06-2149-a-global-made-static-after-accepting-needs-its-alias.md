# A global made static after its users were accepted needs its alias

Family: tools

**Symptom:** `build.py --link-only` fails with `undefined reference to
'_local_src_RenderWare_world_baworobj___rpTieFreeListBlockSize'` from functions accepted earlier
(`RpTieSetFreeListCreateParams`), after their `extern` globals were made `static` as Android has them. `try-func.py` still
says they match, and `--accept` of other functions of the file went on without refusing, writing rows like
`_RpWorldRegisterPlugin,loc_74fc58 + 120` and `_RwResourcesFreeResEntry,__rwResourcesClose + 96` for functions compiled in
other files (#344).

**Try:** run `build.py --link-only` right after changing a global's linkage, before accepting anything. Add the static's
row by hand (`__local_<file>__<name>,<label>`, as `try-func.py`'s listing gives it), delete the `+ N` rows (a name compiled
elsewhere resolves by itself), and link again: it ended in `matches`.
