# Functions filed under p2altmdl.cpp come from five RenderWare objects

Family: game

**Symptom:** `config/functions.csv` gives the 26 functions from `80f070` to `810a9f` to `RenderWare/src/pipe/p2/p2altmdl.cpp`.
Their sizes, in order, are the sections of five SDK objects, all with the game's bytes where they were compared:
`80f070` is `_rxPacketDestroy` (`rwcore.lib`'s `p2altmdl.obj`, whose other two functions aren't in the game); `80f0d0`-`80ffdf`
are `p2dep.obj`'s ten (`_rxChaseDependencies`, then `sub_80f460` = `_ReqCreate`, `ReqAddEntry`, `sub_80f540` =
`_IoSpecSearch4Cluster`, `PropDownElimPath`, `TraceClusterScopes_1` = `_ForAllNodeReqsAddOutputClustersAndBuildContinuityBitfields`,
`TraceClusterScopes`, `sub_80fba0` = `_AssignClusterSlots`, `ForAllNodesWriteClusterAllocations`, `sub_80ffb0` =
`_MyEnumPipelineClustersCallBack`); `80ffe0`-`8103cf` are `resmem.obj`'s eight (`sub_810040` = `_rwResHeapFree`,
`sub_810140` = `splitBlock`, `sub_8101b0` = `_rwResHeapCalloc`, `sub_8101f0` = `_rwResHeapRealloc`, `sub_810330` =
`_rwResHeapGetStats`); `8103d0`-`8106ff` are `p2resort.obj`'s two (`sub_810630` = `_rxSelectionSort`); and `810700`-`810a9f`
are the first five of `rpmatfx.lib`'s `rpmatfx.obj`, whose sixth, `RpMatFXPluginAttach` (`810aa0`), starts `rpmatfx.cpp`'s
own chunk.

**Try:** they're in `src/RenderWare/src/pipe/p2/p2altmdl.c`, `p2dep.c`, `p2resort.c`, `src/RenderWare/src/plcore/resmem.c` and
`src/RenderWare/plugin/matfx/rpmatfx.c` (#381). Their rows in `functions.csv` could move to those units.
