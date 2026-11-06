# The PC's pipeline plugin only reads its chunk

Family: game

**Symptom:** Android's `PipelinePluginAttach` registers a write callback and a `PipelineStreamGetSize` that returns 0 when the
atomic's pipeline ID is 0, but on PC `RpAtomicRegisterPluginStream` gets `NULL` for the write callback, and the get-size
callback at `0x72FBC0` is `mov eax, 4; ret`.

**Try:** write it as `return sizeof(uint32);` with no `PipelineStreamWrite`, as `PipelinePlugin.cpp` does: the PC game only
reads the chunk.
