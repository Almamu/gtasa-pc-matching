# Where the callee-saved pushes go follows the shape of the returns

Family: flow

**Symptom:** the body matches, and only the prologue differs: `BreakableStreamRead` came out with `push ebx` and `push edi` at
the top, where the original pushes them after its test, in the block that uses them, with `pop` before the shared return.
`BreakObject_c::Init` was the other way round: the original pushes all four at the top and has one shared failure path at the
end, where Android's three `return false`s each got an epilogue of their own and `push ebx` late.

**Try:** `if (*ppInfo == NULL) return pStream;` instead of wrapping the body in `if (*ppInfo)` moved the pushes down, and the
function matched. `if (a && b) { if (c) { ...; return true; } } return false;` moved them up, and took Init from 507 bytes to a
register swap. Android's source can have either shape, whatever the original had, so look at the pushes first.
