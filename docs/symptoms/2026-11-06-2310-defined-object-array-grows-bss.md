# A defined array of objects with constructors grows .bss

Family: tools

**Symptom:** `build.py` ends in `link failed` with `section _TEXT_HA VMA [00c9e000,00caebff] overlaps section .bss`, after
adding `CPedScriptedTaskRecordData CPedScriptedTaskRecord::ms_scriptedTasks[128];` to `src/Game/Peds/PedTaskRecord.cpp`. That
class has a constructor and an inline destructor, and the row for the array in `config/aliases/` was there. `try-func.py` had
accepted the functions using it, so only the link shows this. Why the compiled copy wasn't thrown away wasn't looked into.

**Try:** leave the array undefined, with only its declaration in the class, and the alias does the rest: the link then
matched, with the functions of that file still comparing clean.
