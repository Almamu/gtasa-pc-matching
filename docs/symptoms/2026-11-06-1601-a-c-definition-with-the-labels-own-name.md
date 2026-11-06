# A C definition with the asm label's own name

Family: tools

**Symptom:** the link fails with `multiple definition of 'cameraTKList'` (or `_rwCameraFreeListBlockSize`,
`_rwVectorSetMultFn`), between the asm and `build/src/*.ready.obj`'s `.unused` section. RenderWare is C, so a name that
isn't accepted, a global or a function still in another chunk, compiles to the same symbol as its asm label, and the
compiled copy isn't made local. C++ never meets this, as `cl`'s names never look like the asm's Itanium ones.

**Try:** declare the global `extern` rather than defining it, with its value in a comment, and take a function you need
defined, as `_rwVectorOpen` needed `_rwVectorSetMultFn` to inline it, or put it under `#ifdef NONMATCHING` (#358). A
`static` function inlined everywhere isn't emitted, so it doesn't collide.
