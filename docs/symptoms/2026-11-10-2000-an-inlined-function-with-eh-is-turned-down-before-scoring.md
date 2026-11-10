# The original inlines a function with exception handling that cl turns down before scoring

Family: calls

**Symptom:** the original has the whole of `CPopulation::PlaceCouple` (613d60, 1200 bytes, with its own EH funclets)
inlined in `CPopulation::AddToPopulation` (614720, #245), its states numbered in the caller's EH table, and an
out-of-line copy at 613d60 that nothing calls. Ours calls it, and is 0x443 bytes short. The logging compiler shows
`caller CPopulation::AddToPopulation callee CPopulation::PlaceCouple go=0 cost78=1190 size68=949 flags64=156a final=-1
early=-1 weighted=-1`: turned down before any scoring, where the callees it scores have `early` and `weighted` values.
PlaceCouple has a `new` of a task (so EH) and a `CVector` by value, both of which the inliner refuses at that stage.

**Try:** not found yet. `__forceinline` on PlaceCouple's definition inlines it (the function comes out 0x1272 bytes
against 0x1250), but then the matching build has no out-of-line copy for 613d60, so it's only good for comparing the
rest of the caller. Defining the caller after PlaceCouple in the file is needed either way.
