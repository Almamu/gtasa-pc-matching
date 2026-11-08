# A self tail call becomes a loop

Family: calls

**Symptom:** the original calls itself and returns (`push 2; push edx; call <itself>; ret 8`), where yours has no call:
cl 13 at `/O2` turns `return F(args);` inside `F` into a jump back to its start, after storing the new argument (`mov eax,
1; jmp` back into the switch), and every block after it moves. Seen in `CAEVehicleAudioEntity::GetVolForPlayerEngineSound`
(`4f5d00`, #137), whose `AE_SOUND_PLAYER_OFF` case returns the `AE_SOUND_CAR_ID` volume.

**Try:** assign the call to a local and return that: `Vol = GetVolForPlayerEngineSound(vp, AE_SOUND_CAR_ID); return Vol;`
keeps the call and matched. `return CAEVehicleAudioEntity::GetVolForPlayerEngineSound(...)` and `return this->...` still
became the loop.
