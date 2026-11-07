# A function that calls one defined further down is emitted after it

Family: calls

**Symptom:** a file's functions sit in the binary in an order that isn't its source's: `CustomBuildingPipeline.cpp` (#223)
has `DestroyPipe` at `5d7380`, then the instance and render callbacks, `CreateCustomObjPipe`, the env map getters and
setters, and only then `CreatePipe`, `CustomPipeMaterialSetup` and `CustomPipeAtomicSetup` (`5d7d90` to `5d7e50`), where
Android's file starts with the constructor, the destructor, `CreatePipe`, `DestroyPipe`, `CustomPipeMaterialSetup` and
`CustomPipeAtomicSetup`. Written in Android's order, `cl` 13 emits the object's sections in exactly the game's order (read
with `llvm-objdump -t` on `build/src/<unit>.obj`): each of those three calls or takes the address of a function defined
below it (`CreateCustomObjPipe`, `SetFxEnvTexture` and the getters, `CustomPipeMaterialSetup`), and comes out after it.
The empty constructor and destructor come out first, before `DestroyPipe`, which put them at `5d7360` and `5d7370`
(`mov eax, ecx` / `ret` and `ret`), filed under the previous file's chunk.

**Try:** a function that calls nothing of its own file stays in source order; one that does moves to after the last of
its callees. Use it to place unnamed functions at a file's edge: here `sub_5D7360` and `nullsub_355` matched as
`CCustomBuildingPipeline`'s constructor and destructor, and `sub_5D7EA0`/`sub_5D7EB0`, the same pair of bodies right
before `CCustomBuildingRenderer::Initialise`, are likely `CCustomBuildingRenderer`'s.
