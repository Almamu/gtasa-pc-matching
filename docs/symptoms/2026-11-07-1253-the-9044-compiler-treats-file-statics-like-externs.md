# The 9044 compiler orders file statics' loads and stores like an extern's

Family: data

**Symptom:** a RenderWare function whose SDK object (48 build 9044) has the game's bytes matches but for where one load
or store of a `static` global goes. `cl` moves it across a call or a store through a pointer, as nothing can reach a
file static whose address isn't taken, and the original keeps it in source order or reloads it. Seen in #341:
`_rwD3D9Im2DRenderOpen` (`d3d92drend.c`), where cl hoists `IB2DOffset = 0;` above the first test and the original stores
it among `CreateIndexBuffer`'s pushes; `RwD3D9SetMaterial` (`d3d9rendst.c`), where cl sinks `LastMaterialFlags = 0;` past
`SetMaterial`'s pushes; and in `d3d9vertexbuffer.c` the original loads `DynamicVertexBufferList` again after an inlined
`RwD3D9DynamicVertexBufferDestroy` stores through a list entry, and `StrideList`'s new head is stored in source order.

**Try:** declare the global `extern` (declared, not defined: a defined C global gets allocated a second time and the
link fails with `.bss` overlapping `_TEXT_HA`). That matched `RwD3D9SetMaterial` and put `IB2DOffset`'s store in place,
a FAKEMATCH (#967). It's not enough where the 9044 compiler also keeps the global in a register across the loop
(`_rwD3D9DynamicVertexBufferRelease`) or reads it after stores to another global
(`_rwD3D9DynamicVertexBufferManagerForceDiscard`): those stay drafts.
