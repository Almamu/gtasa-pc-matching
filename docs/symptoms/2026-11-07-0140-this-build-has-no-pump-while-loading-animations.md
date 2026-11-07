# This build has no pump while loading animations

Family: game

**Symptom:** `build.py --nonmatching --link-only` stops at `undefined reference to ?CheckForPump@@YAXXZ`, with
`CAnimManager::LoadAnimFile` from Android as a draft.

**Try:** remove the call. `4d47f0` has no such call: the list of calls in its asm holds only `RwStreamRead`, `strncmp`, `__ftol2`,
`SetNumFrames`, the name setters and `new`. Its file names are also longer than Android's: `LoadAnimFile(const char *)` has a
buffer of 260 bytes, not 256, and copies with `sprintf(buffer, "%s", name)`.
