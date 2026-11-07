# The same assignment in both arms moves a frame slot

Family: locals

**Symptom:** two stack locals have traded places (`[esp + 8]` and `[esp + 0xc]` swapped, so their initial stores come in
the other order too), and reordering their declarations changes nothing. In `CEventGroup::GetHighestPriorityEvent`
(`4ab7c0`, #86) the original keeps `pHighestPriorityEvent` below the loop counter `i`; Android's single
`if (cond ? iPriority > iHighest : iPriority >= iHighest) { if (AffectsPed) { ... } }` put `i` below it. Writing the test as
an `if`/`else` with `continue`s got the branches right but not the slots.

**Try:** give the local more references in the source, even ones the compiler merges again. Repeating the update in both
arms, `if (type == EVENT_SCRIPT_COMMAND) { if (iPriority > iHighest && AffectsPed(...)) { iHighest = iPriority; pHighest =
pEvent; } } else if (iPriority >= iHighest && AffectsPed(...)) { iHighest = iPriority; pHighest = pEvent; }`, comes out with
one tail-merged copy of the stores, and matched. This fits [slot references are counted before
merging](2026-11-06-2246-slot-references-are-counted-before-merging.md). The two stores had to be in that order, `iHighest`
first, as the original stores `edi` before `esi`.
