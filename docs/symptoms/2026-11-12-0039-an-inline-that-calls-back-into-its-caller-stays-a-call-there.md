# An inline that calls back into its caller stays a call there

Family: calls

**Symptom:** a header inline is inlined into most of its callers but called out of line from one or two, though they
pass a constant just as the others do and the logging compiler scores the inlined call as cheap (`early=-85`). Seen in
`CCheat::AllCarsAreShitCheat` (4394b0) and `AllCarsAreGreatCheat` (4394e0), which `push 2Eh/2Fh; call 439a10`
(`ClearVehiclePopulationCheats`), where BeachParty, Funhouse, Ninja and CountrysideInvasion inline it.

**Try:** look at what the out-of-line copy does where those callers' own cheat is concerned. 439a10 clears the two
cheats' flags with a plain `mov byte ptr [...], 0`, which is what `AllCarsAreShitCheat()` inlined there comes to (its
toggle of a flag known to be set, then nothing). Android's inline calls `AllCarsAreShitCheat()` and
`AllCarsAreGreatCheat()`, which call it back: with those calls in the inline, cl keeps the call in the two cheats (it won't
inline round the cycle), the others still inline it, and the copy still stores 0. All of cheat.cpp matched that way with
the constants passed directly, and the local that hid them (FAKEMATCH #1517) went. A body simplified to what the asm
shows can hide a call that decides the inlining.
