# An inline's if chain, where Android has a switch, also fixes its inlined callers

Family: calls

**Symptom:** the out-of-line copy of a small header inline (`CFollowLeaderOffSets::GetOffSet(int, int)`, 611f20) zeroes
the index first (`xor edx, edx`) and compares one value after another, each hit returning `lea eax, [ecx + edx*8]`,
where Android's nested switches give a different shape. A caller that inlines it with constant arguments
(`CPopulation::PlaceCouple`, 613d60) loads the folded address into a register (`mov eax, offset`, then `[eax]` and
`fld [eax + 4]`) where the switch version folds it into both loads.

**Try:** write the inline as an if/else-if chain with `int index = 0;` before it and no `else` for the defaults. The copy
and the caller both matched; nothing else changed in the full build, as the other user (TaskSeekEntity.cpp) calls the copy.
