# A global's label that isn't Android's fails the name check

Family: data

**Symptom:** the bytes match, but `try-func.py` reports `+3b: ?ms_pEntryInfoNodePool@CPools@@2PAV?$CPool@VCEntryInfoNode@@V1@@@A
went to EntryInfoNodePool`, in `CEntryInfoList::Flush`. The asm names the global `_EntryInfoNodePool`, which is neither
Android's name nor a placeholder (`sub_`, `unk_`, `dummy_`...), so a declared-only global under Android's name can't agree
with it. `_NodeRoutePool` and `_TaskAllocatorPool`, beside it in `CPools::Initialise`, are the same.

**Try:** rename the label in `asm/` to Android's mangled name, in the file that defines it and every file that refers to it
(`grep -rlw _EntryInfoNodePool asm`, then `sed 's/\b_EntryInfoNodePool\b/_ZN6CPools21ms_pEntryInfoNodePoolE/g'`, 7 files),
and run `build.py` again before comparing. Flush then matched, and the build still ends in `matches`.
