# The SDK's rwcore.lib has the game's RenderWare bytes

Family: tools

**Symptom:** a RenderWare function won't match and it isn't clear whether that's the source or the compiler.

**Try:** compare with the object in `deps/rw36/RW36/Graphics/rwsdk/lib/d3d9/release/rwcore.lib`. Its members have long names
(`/2361`), which GNU `ar` can't extract by name, so read the archive's `//` member for them and take the body out by its offset.
`C:/daily/rwsdk/src/obj/d3d9r/baresour.obj` has every function of `baresour.c` with the game's bytes, stamped `@comp.id`
`0x302354` (48 build 9044), where `cl` 13.00.9466 stamps `0x1c24fa`. So what's left of `_rwResourcesPurge` (registers),
`RwResourcesSetArenaSize` (one byte, two registers swapped) and `RwResourcesAllocateResEntry` (inlining) is that compiler's code
generation, not the source (#375). The object also shows which externals each function calls, by name, and the file's order.
