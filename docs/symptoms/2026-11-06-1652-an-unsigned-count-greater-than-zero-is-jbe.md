# An unsigned count tested with jbe is `> 0`

Family: flow

**Symptom:** everything matches but one branch, `je` here where the original has `jbe`, after a `test` of an unsigned
member against itself: `test edx, edx` / `jbe` in `_rpSkinSplitDataStreamGetSize`, where Android writes
`if (skin->skinSplitData.numMeshes)` on an `RwUInt32`.

**Try:** `if (count > 0)`. On an unsigned value that's the same test as `!= 0`, but `cl` keeps the unsigned comparison's
`jbe` (`ja` for the other arm). `_rpSkinSplitDataStreamGetSize` matched with it, and `_rpSkinSplitDataStreamWrite`'s
`jbe` came out the same way (#352).
