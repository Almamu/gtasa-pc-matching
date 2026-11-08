# Two choices cl makes on its own in CGarage::Update

Family: flow

**Symptom:** in `CGarage::Update` (`44aa50`, 0x1e70 bytes, #44) every instruction matches and the size is the same, but
(1) the original cross-jumps the respray and bomb shops' `if (IsPlayerOutsideGarage(0.0f)) SetState(GSTATE_OPEN)` into the
doors-opening tail (`jmp 44bcc5`) and keeps the impound's `if (RestoreCarsForThisImpoundingGarage(...)) SetState(GSTATE_OPEN)`
whole, while cl merges the impound's and keeps the respray's; and (2) in three of the five
`(FindPlayerCoors(-1).x - (MinX + MaxX) * 0.5f) * (FindPlayerCoors(-1).x - ...)` sums the two `fsubr [ebp]`/`fsubr [edi]` come
the other way round, both ways round in the original itself.

**Try:** nothing found. With the impound written `== true` (no merge) the respray's still doesn't merge; reordering
the respray or bomb cases, `0.5f * (...)`, `(MaxX + MinX)`, `/ 2.0f`, dropping the empty `case`s and reordering the locals
changed nothing. Left a draft.
