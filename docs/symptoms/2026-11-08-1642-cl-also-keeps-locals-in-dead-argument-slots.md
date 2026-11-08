# cl 13 keeps locals in dead argument slots too

Family: locals

**Symptom:** a RenderWare function keeps a local in an argument's slot once the argument is in a register or no longer
needed (`lea ecx, [esp + 14h]` for `RwD3D9GetRenderState`'s output, over `desc`). This has been read as a 9044 compiler
trait that cl 13 can't give.

**Try:** cl 13 does it as well, when the argument is dead: `_rpD3D9VertexShaderUpdateFogData` (7618b0, #341,
d3d9vertexshader.c) matched with a plain `RwReal fogDensity;` in the case's block, and `_rpD3D9SkinFFPAtomicRender`
(7c85b0) with a plain `RwUInt32 lighting;`. Where there are two such locals it can pick the other slot for each
(`_rpD3D9SkinVertexShaderBeginCallBack`, 7cb190, a draft), so check which slot the original uses before giving up on one.
