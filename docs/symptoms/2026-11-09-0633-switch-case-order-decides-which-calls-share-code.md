# The order of a switch's cases decides which of their calls share a block

Family: flow

**Symptom:** in a switch whose cases each make the same call with a different constant, the original shares the call
between two cases (`push 100.0; ` falling into the loads and the call, and another case doing `push 1000.0; jmp` to it),
where ours gives each its own copy with the loads before the constant's `push`. Everything else is the same.
`CStats::DisplayScriptStatUpdateMessage` (55b980, #169).

**Try:** move the cases around in the source. With the girlfriends' case (100.0) written before RESPECT_TOTAL (1000.0),
where Android has it after, the girlfriends' call and the skills' `if (!(fValue <= 1.0f))` call shared one block as in
the original, and the function matched; four other orders didn't. The code layout follows the jump table's targets, so
it didn't change. In `GetFatAndMuscleModifier` (559af0) swapping two cases moved their code instead, and the shared tail
stayed in the later one: that one is still a draft.
