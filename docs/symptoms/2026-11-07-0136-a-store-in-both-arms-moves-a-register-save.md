# A store written in both arms of an if moves a register save

Family: locals

**Symptom:** the original keeps a long-lived local in `edi` (pushed in the prologue, as `rep stosd` needs it anyway) and
saves `esi` only around a short-lived one (`push esi` just before the block that sets it, `pop esi` straight after its
last test), where cl gives the long-lived one `esi`, the short one `edi`, and pushes both in the prologue. Seen in
`CdStreamInit` (`406b70`, #8): `pTempBuffer` lives to the end, `rt` from `CdStreamRead` to `if (rt != 1)`.

**Try:** `streamingInitialized = TRUE; if (rt != 1) { ... }` gave cl's choice. Moving the store into both arms,
`if (rt == 1) { streamingInitialized = TRUE; } else { streamingInitialized = TRUE; ... }` (or the arms the other way
round), matched: the bytes around it are the same, as `*a-store-between-test-and-jump*` says, but the allocation changes.
Declaration order, a block around `rt`, `void *`, and the init loop as two loops or a `memset` didn't.
