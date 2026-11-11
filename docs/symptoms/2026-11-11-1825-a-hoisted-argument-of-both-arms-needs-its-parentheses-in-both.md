# A hoisted argument of both arms needs its parentheses in both

Family: floats

**Symptom:** `if (b) f(..., a + d, z); else f(..., a + d, -100.0f);`: cl hoists the shared `fld a; fadd d` above the
`je`, and the original loads the float before the bool (`fld [a]; mov al, [b]; test al, al; fadd [d]; je`) where ours
loads the bool first (`mov al; fld; test; fadd; je`), 4 bytes. Seen in the five `CRunningScript::Locate*Command`
drafts (script5.cpp) before their HighlightImportantArea calls; locals counts, types, `!b` arms and a `?:` argument
didn't move it, and wrapping the argument in one call only made it 10 bytes.

**Try:** parentheses round that argument in both calls, `(TargetY + TargetDepth)`. All five matched
(LocateCharCommand, LocateCharCharCommand, LocateCharCarCommand, LocateCharObjectCommand, LocateCarCommand). The
parentheses search tries one site at a time, so it can't find fixes that need the same change at two sites: try pairs
by hand where cl merges code from two arms.
