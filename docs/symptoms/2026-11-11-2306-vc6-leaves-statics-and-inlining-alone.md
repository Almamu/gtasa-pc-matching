# VC6 leaves statics and inlining alone where cl 13 needed bending

Family: calls

**Symptom:** a RenderWare file built with VC6 has a function made external, wrapped in `#pragma auto_inline(off)` or
marked `__forceinline` (or defined out of its address order to be inlined) because cl 13 gave a static its own register
convention, inlined what the original calls, or didn't inline what the original does. Those FAKEMATCH tags give cl 13 as
the reason.

**Try:** the plain form, as Android and the SDK's object have it. Under VC6 SP5 with the Processor Pack each of these
matched, with every other function of the file still matching (#1832's compiler): `static` for `ChunkIsComplex`
(babinary.c, #458), `HeapSuperBlockReset` and `HeapAllocFrom` (p2heap.c, #458), `splitBlock` (resmem.c, #821, with its
`auto_inline(off)` gone), `QuatFromXDiagDomMatrix`, `QuatFromYDiagDomMatrix` and `QuatFromZDiagDomMatrix` (rtquat.c),
`PNGWrite` and `PNGFlush` (rtpng.c); external, as the SDK declares them, for `_rtDictSchemaInitDict` (#685) and
`_rpWorldUnregisterWorld` (#443); no `auto_inline(off)` round `RtAnimInterpolatorCreate` (#1771) or
`_rwDeviceSystemRequest` (#501); no `__forceinline` on `CorePluginAttach` (#501) or on `HeapGrow`, which VC6 inlines into
`RxHeapAlloc` by itself; and `RpHAnimHierarchyDestroy` (#805) plain and at its address, after `RpHAnimHierarchyCreate`,
where VC6 still inlines it into `HAnimDestructor` further up the file. It doesn't always hold: `_rwD3D9LightDirectionalEnable`
still needs its `__forceinline` (#1032), and `~flags & rwRESHEAP_BLOCKUSED` its `~` (#821). A function only drafts call
still has to stay external, or the matching build drops it (`ReallocAndFixupSuperBlock`, `PipelineTopSort`, `LeafAddPixel`).
