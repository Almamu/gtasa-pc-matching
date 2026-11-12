# An unused local still emits the inline's copy

Family: calls

**Symptom:** Pools.cpp's run has a 32-byte loop counting a pool's used slots after each pool type's constructor and
`Flush` (`550230`, `550300`, ... `550ef0`, fifteen of them), nothing calls them, and `CPools::ShutDown` (`5519f0`) is already
matched without any such count.

**Try:** Android's dead line at the top of `ShutDown`, `int32 spaces = ms_pPtrNodeSingleLinkPool->GetNoOfUsedSpaces();`:
cl drops the computation, so `ShutDown` stays byte for byte the same, but still emits
`CPool<CPtrNodeSingleLink>::GetNoOfUsedSpaces`'s out-of-line copy in that pool's group (`550230`). The other fourteen
groups have the same copy, so the original counted every pool (Vehicle's and Object's come from earlier files), but
Android has only the one line, so the rest stay in asm.
