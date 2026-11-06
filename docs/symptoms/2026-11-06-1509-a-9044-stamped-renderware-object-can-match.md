# A 9044-stamped RenderWare object can match

Family: tools

**Symptom:** a RenderWare file looks like it may never match, because its object in the SDK's `rwcore.lib` is stamped
`@comp.id` `0x302354`, tool 48 build 9044, not the `cl` 13.00.9466 used here. `bafsys`'s object (`/2361` in
`deps/rw36/RW36/Graphics/rwsdk/lib/d3d9/release/rwcore.lib`) is stamped that way.

**Try:** compile it anyway with `/O2 /G5`. All three of `bafsys.c`'s functions (`rwfexist`, `_rwFileSystemOpen`, a store to
`RWSRCGLOBAL(fileFuncs)` for each of eleven pointers that reloads `RwEngineInstance` each time, and the empty
`_rwFileSystemClose`) matched on the first try with Android's source (#368). The stamp alone isn't a reason to give up on a
file. These are small functions with little to schedule, so a larger one may still differ.
