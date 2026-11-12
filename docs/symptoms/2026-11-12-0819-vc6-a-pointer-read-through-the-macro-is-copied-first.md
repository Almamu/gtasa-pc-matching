# VC6: a pointer read through the plugin macro each time is copied to its variable before it's used

Family: locals

**Symptom:** a pointer local set from another pointer plus a constant (here `uvAnim = &matFXData->data[0].data.uvAnim`,
offset 0) and then dereferenced: the original copies the value into the local's register first and reads through
that (`mov ebx, eax; mov esi, [ebx]`), where VC6 reads through the source's register and copies afterwards
(`mov esi, [eax]; mov ebx, eax`). Seen in `_rpMatFXD3D9AtomicMatFXDefaultRender` (812ac0, one instruction's place,
through four passes).

**Try:** drop the intermediate local and read through the SDK macro at each use, as Android's matfx code does
(`&(*MATFXMATERIALGETDATA(instancedData->material))->data[rpSECONDPASS].data.uvAnim`, and the NULL and flags tests
through it too): VC6 then CSEs the loads into a temporary and the variable gets its copy before the read. Matched
812ac0. It didn't help `_rpMatFXD3D9VertexShaderAtomicDualRender` (816a80), whose rotation is elsewhere.
