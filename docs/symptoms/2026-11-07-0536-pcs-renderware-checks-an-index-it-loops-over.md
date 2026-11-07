# PC's RenderWare checks an index it's already looping under

Family: game

**Symptom:** inside a `for (k = 0; k < req->numused; k++)` loop the original tests `k` against the count again before
taking the element, and uses NULL when it fails: `cmp edi, [eax]` / `jae` to an `xor esi, esi`, then `add esi, ebx` on
the other path. Every walk over a node's `reqentries` in `p2dep.c` (#381) does it; the SDK's `p2dep.obj` (48 build 9044)
has the game's bytes, and Android's code takes `&req->reqentries[k]` directly.

**Try:** `reqentry = (k < req->numused) ? &req->reqentries[k] : NULL;`. With it `_TraceClusterScopes` went from 188 lines of
difference to 47, and `_ForAllNodeReqsAddOutputClustersAndBuildContinuityBitfields` matched but for its error blocks' order.
