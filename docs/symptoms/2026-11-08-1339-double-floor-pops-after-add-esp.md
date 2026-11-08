# A popped floor result after add esp, 8

Family: floats

**Symptom:** a `floor` call whose result is unused ends `call _floor; add esp, 8; fstp st(0)` in the original, and
`fstp st(0); add esp, 8` in ours. `CStreaming::DeleteAllRwObjects` (4090a0) computes two unused sector numbers.

**Try:** `floor(...)` in place of `CMaths::Floor(...)` (whose `floorf` converts the result back to `float`):
`posnSectorX = floor(cameraPosn.x / 50.0f + 60.0f);`. It matched at once, with both written that way.
