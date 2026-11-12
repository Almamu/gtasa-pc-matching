# Under VC6 a statement's place decides a load's or a register's, where cl 13 moved it freely

Family: order

**Symptom:** a RenderWare draft built with VC6 differs only in where one value is loaded or in which register a counter
lives: `RwTexDictionaryStreamRead` (804c30) loads `&RWSRCGLOBAL(dOpenDevice)` after `RwStreamRead` where the original
has it before; `_rpD3D9SkinVertexShaderBeginCallBack` (7cb190) reads the geometry before clearing the descriptor;
`WorldAtomicSync` (7507e0) keeps the world in ebx and clears ebx for the stack index after the inlined
`RpAtomicGetWorldBoundingSphere` call, where the original keeps the world in a slot and clears ebx before the call.

**Try:** move the statement to where the original does it. `RwDevice *device = &RWSRCGLOBAL(dOpenDevice);` among the
block's declarations; `*(RwUInt32 *)desc = 0;` before `atomic = ...; geometry = ...; flags = ...;` (initialised
declarations had them first); `nStack = 0;` at the top of the inlined `WorldAttachAtomicSphere` (with the sync tested
positively, as in docs/symptoms/*vc6-gives-an-early-null-return-its-own-epilogue*). All three matched.
