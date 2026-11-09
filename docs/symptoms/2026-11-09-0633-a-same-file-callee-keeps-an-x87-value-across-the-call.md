# A callee defined in the file keeps a float on the x87 stack across the call

Family: calls

**Symptom:** the original adds to a float global, stores it with `fst`, calls a function and goes on using `st(0)`
afterwards (`fcom 1000.0`, then one `fstp` back to the global), where ours stores with `fstp` and loads the global again
after the call. In `CStats::IncrementStat` (55c180, #169) the call is `IsStatCapped(index)`.

**Try:** define the callee in the same file. With `IsStatCapped` (559630) declared only, no form of
`StatTypesFloat[index] += amount; if (IsStatCapped(index)) StatTypesFloat[index] = CMaths::Min(StatTypesFloat[index], 1000.0f);`
kept the value (a `float` local spilled it to the stack instead). Once `IsStatCapped` was written in Stats.cpp, cl knew it
writes no memory and kept `st(0)` across the call, with Android's plain form. This is the x87 side of
`2026-11-08-1831-a-same-file-callee-that-only-reads-keeps-a-pointer-live.md`. The same file showed cl knowing which
registers a same-file callee leaves alone: `CStats::DisplayScriptStatUpdateMessage` keeps `edx` across
`FindMaxNumberOfGroupMembers`.
