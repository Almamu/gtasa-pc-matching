# An unreferenced function taking registers is a static that inlined everywhere

Family: calls

**Symptom:** a function that nothing refers to reads an argument from `eax`, `ebx`, `ecx` or `esi` that its code never sets, and its
body also appears inside its neighbours. `sub_5DB4E0`, `sub_5DD040`, `sub_5DD090` and `sub_5DD0E0` are like that in
PC_PlantsMgr.cpp. A static function that is called takes registers the same way: `loadGrassModelSet` gets `ecx` and `eax`.

**Try:** a `static` function in the same file, called from where its body is inlined. cl picks the same registers and still emits the
function, so they match with no calling convention written. The caller has to be in the compiled file for that, so a draft that's
the only caller stays out of `#ifdef NONMATCHING`, with a comment saying so, or cl drops the static and it can't be accepted.
