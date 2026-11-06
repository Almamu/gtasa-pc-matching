# Objects copied from another checkout hide a renamed label

Family: tools

**Symptom:** on a fresh worktree whose `build/` was copied from the main checkout, `build.py` ends in `link failed` with
`undefined symbol '_ZN23CAEPedSpeechAudioEntity10InitialiseEP7CEntity' referenced in expression`, though the asm file at
`004e68d0` defines that label. `try-func.py` then says the constructor's call `went to ...InitializeEP7CEntity`, the old
spelling (#449 renamed it), as it reads labels from the stale map. `build/obj/004e68d0_*.obj` still had the old label:
`build.py` reassembles a file only when its `.obj` is older than the `.asm`, and the copied objects were newer than the
checkout's asm files.

**Try:** `find asm -name '*.asm' -exec touch {} +` and run `build.py` again. Every file goes stale, the content-keyed object
cache hands back the unchanged ones, and the renamed ones are reassembled (#233, `CEmergencyPed`'s constructor). The build
then ended in `matches` and the constructor matched.
