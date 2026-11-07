# The functions filed under bamesh.cpp are three SDK objects

Family: game

**Symptom:** #346 (`RenderWare/world/bamesh.cpp`, `758940`-`75e3ef`) has 54 functions, from `_rpMeshClose` to
`_rpWorldPipeAttach`, with the triangle stripper and the default pipelines among them.

**Try:** they're `rpworld.lib`'s `bamesh.obj` (`758910`-`7590ff`), `bameshop.obj` (`759100`-`75d9cf`) and `bapipew.obj`
(`75d9d0`-`75e3ef`, `rwsdk/world/pipe/p2/bapipew.c`), all 56 byte for byte the SDK's once relocations are masked. They're
compiled in `src/RenderWare/world/bamesh.c`, `bameshop.c` and `pipe/p2/bapipew.c`. `bamesh.obj` starts with
`_rpMeshHeaderDestroy` and `_rpMeshHeaderCreate` (`758910`, `758920`), which `functions.csv` files under
`RenderWare/driver/d3d9`. The four `sub_75bb20`-`sub_75bc80` are the object's statics `_rpTriStripTunnelEdges`,
`_rpTriStripPolygonNumStripEdges`, `_rpTriStripTunnelCheckStrips` and `_rpTriStripTunnelCost`, in that order, which
are also Android's names.
