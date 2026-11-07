# A static array's data check takes the padding after it

Family: data

**Symptom:** a function that matched starts failing `try-func` with `data at <addr> differs: ...00000000 against
...00000100`: the first bytes are the array's, the last four aren't. Seen in `CPostEffects::SetFilterMainColour` and
`ColourFilter` (#40) once `FX_SPEED_VARS` was defined after `static RwImVertexIndex pe_index[6]`: `pe_index` is 12 bytes,
`cl` pads `.data` to 16 before the next global, and the check compares from the symbol to the next one, padding
included, against the original's next bytes (here a second index list under the same label `unk_8d5174`).

**Try:** order the definitions so that the short array isn't followed by padding: define the 4-aligned or larger data
first (`FX_SPEED_VARS` before `pe_vertex`/`pe_index`, which is also Android's order), or declare the array `extern`.
Rerun `try-func.py --all` after adding any initialised global to a file that already has matched functions.
