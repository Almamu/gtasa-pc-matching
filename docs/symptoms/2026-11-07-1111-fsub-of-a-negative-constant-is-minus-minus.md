# `fsub` of a negative constant is `x - -c`

Family: floats

**Symptom:** the original has `fsub dword ptr [c]` where `c` holds `-3000.0f` (`0xc53b8000`), and Android's
`(X + 3000.0f) / 750.0f` gives `fadd` of `3000.0f`, with the constant check failing on its value. Seen in
`CPathFind::FindRegionForCoors` and its inlined copies (`44d830`, `44d890`, `44d8c0`, `AreNodesLoadedForArea`,
`MarkRegionsForCoors`, #25), while `FindXCoorsForRegion` in the same file has a plain `fsub` of `+3000.0f`.

**Try:** subtract the negative constant, `(X - -PATH_MAP_HALF_WIDTH) / PATH_MAP_AREA_SIZE`: `cl` keeps the subtraction and
the negative constant as written. All five matched. The original probably names the map's minimum coordinate (-3000).
