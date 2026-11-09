# CPatrolRoute::Add keeps its false return at the end

Family: flow

**Symptom:** `CPatrolRoute::Add`'s out-of-line copy (46ae80) is `cmp eax, 8; jge <end>` with `xor al, al; ret 8` after
the `mov al, 1` path, where Android's `if (m_iRouteSize >= MAX) return false;` gives the early `xor al, al; ret 8` at
the top.

**Try:** write it as `CPointRoute::Add` is: `if (m_iRouteSize < MAX_NUM_ROUTE_ELEMENTS) { ...; return true; } return
false;` (Route.h, #29). The copy then differs from the original only in the crack's swapped base and index and a
shorter `lea ebx, [ebx]`, and is `--equivalent`.
