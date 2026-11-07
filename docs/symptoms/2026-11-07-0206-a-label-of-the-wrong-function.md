# An Android label on the wrong function

Family: tools

**Symptom:** a placeholder-looking function in the right file has no label, while its Android name sits on a function
elsewhere that does something else: `_ZN23CCustomBuildingPipeline17GetFxEnvShininessEP10RpMaterial` labels `5d9570`, a
function that copies `CCustomCarEnvMapPipeline::fakeEnvMapPipeMatData` into a new pool entry, right before
`CCustomCarEnvMapPipeline::pluginEnvMatDestructorCB`, and every env map setter calls it. That's Android's
`CCustomCarEnvMapPipeline::DuplicateCustomEnvMapPipeMaterialData`. The real `CCustomBuildingPipeline::GetFxEnvShininess`
is `sub_5D7D60`, the last of the run of getters and setters that follows Android's file. The row in `functions.csv` went
with the label, so the function was filed under `CustomBuildingPipeline.cpp`'s chunk (#223).

**Try:** rename the label across `asm/` to the right function's mangled name (`grep -rlw`, then `sed` with `\b`, 11 files
here), write the function in its real file, and accept it there; the name check then passes. Propose the row's move in the
PR, as `functions.csv` can't be changed in one.
