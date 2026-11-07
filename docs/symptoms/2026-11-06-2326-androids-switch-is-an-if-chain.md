# Android's switch is an if chain here

Family: flow

**Symptom:** a jump table or a `cmp reg, 3`, `ja` on our side, where the original compares one value after another
(`test eax, eax`, `jne`, `cmp eax, 2`, `jne`). Android's source has a `switch`.

**Try:** write the `if` chain, with the `case`s in their order in the source. Every `switch (wallId)` in
`Interior_c::FurnishBedroom` and `Interior_c::Lounge_*` matched this way, and so did `dir` and `furnDir` in the office
functions. Statements inside each arm can then need moving: `tileX` and `tileY` go last in `Lounge_AddTV`'s.
