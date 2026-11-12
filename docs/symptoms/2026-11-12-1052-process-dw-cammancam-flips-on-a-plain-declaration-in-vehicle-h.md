# Process_DW_CamManCam flips on one plain declaration in Vehicle.h or Transmission.h

Family: tools

**Symptom:** `CCam::Process_DW_CamManCam` (`51b120`) differs by 109 bytes (from `+1e`) after adding Android's
`uint8 CVehicle::GetCurrentGear() const` to `Vehicle.h`, or `float cTransmission::GetGearMaxVel(uint8)` to
`Transmission.h`, either as an inline or as a bare declaration, at the class's end or among its getters. That widens
symptom 2026-11-12-1009, where a plain declaration in `AnimBlendSequence.h` left it matching: in these classes a
declaration alone is enough.

**Try:** nothing found; `AEVehicleAudioEntity.cpp`'s copies of those two getters (`4f4cb0`, `4f4c00`) stay in asm. Check
any addition to a header Camera.cpp reads with `try-func.py src/Game/Core/Camera.cpp 51b120 --symbol
'?Process_DW_CamManCam@CCam@@QAE_N_N@Z'` (about a minute) before the full build.
