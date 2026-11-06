# A function's label spelt unlike Android's source fails the name check

Family: tools

**Symptom:** the bytes match, but `try-func.py` reports `+49: ?Initialise@CAEPedSpeechAudioEntity@@QAEXPAVCEntity@@@Z went to
ZN23CAEPedSpeechAudioEntity10InitializeEP7CEntity`, in `CCivilianPed`'s constructor. Android's source names the function
`Initialise`, as it does for `CAEPedAudioEntity`, `CAEPedWeaponAudioEntity` and `CAEVehicleAudioEntity`, whose labels agree,
but the asm's label for this one has a `z`.

**Try:** the same as for a global (`*a-global-label-that-isnt-androids*`): rename the label across `asm/` to the source's
mangled name (`grep -rlw`, then `sed 's/\b_ZN23CAEPedSpeechAudioEntity10InitializeEP7CEntity\b/..10InitialiseEP7CEntity/g'`,
5 files) and rebuild. The asm file keeps its name and `config/functions.csv` its row, as the check reads labels from the
map. The constructor then matched.
