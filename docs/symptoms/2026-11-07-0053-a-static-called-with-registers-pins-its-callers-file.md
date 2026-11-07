# A static called with registers pins its caller to its file

Family: calls

**Symptom:** `CPlantMgr::Initialise` (`5dd910`, given to `PC_PlantsMgr_overlay.cpp` by `functions.csv`) calls
`loadGrassModelSet_` (`5dd220`, given to `PC_PlantsMgr.cpp`) with the model table in `ecx` and the name list in `eax`,
and nothing on the stack. cl only invents a convention like that for a `static` function whose callers are all in the
same object, so `Initialise` can't compile to these bytes in a file of its own.

**Try:** a caller like that has to be written in the file that defines the static, here `PC_PlantsMgr.cpp`. The
overlay file is Android's split of it, so on PC both are likely one object. `Initialise` is left in asm for #228.
