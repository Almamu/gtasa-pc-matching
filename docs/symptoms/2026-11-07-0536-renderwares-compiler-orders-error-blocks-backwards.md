# RenderWare's compiler puts a function's error returns in reverse source order

Family: flow

**Symptom:** a RenderWare function matches but for the targets of the jumps to its out-of-line error returns: the blocks
after the function have the same code in the same places, but the original's first block is the last error's.
`_ForAllNodeReqsAddOutputClustersAndBuildContinuityBitfields` (`80f690`, #381) has two out-of-memory errors, and its first
block is the second one's; `_rxChaseDependencies`'s are `_ReqCreate`'s, then the duplicate cluster's, then the NULL
cluster's, where its source tests them the other way round. The SDK's `p2dep.obj` (48 build 9044) has the game's bytes. cl
13 places them in source order.

**Try:** nothing found: testing the result with `== NULL`, assigning it on a line of its own, folding the test before it
into the error's condition, or swapping the `if`/`else` around one of them leave the order as it was. Keep it as a draft.
