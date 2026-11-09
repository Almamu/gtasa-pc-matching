# A local declared where it's first needed drops a store and a frame slot

Family: locals

**Symptom:** your frame is 4 bytes bigger and the prologue zeroes one more slot (`mov [esp+14h], edi`); the original
zeroes it much later, just before a test (`mov dword ptr [esp+10h], 0` before the engine test). Nearly every stack
offset differs. `CAutomobile::ProcessControl` (`6b1880`, #273), Android's `float fDriveForce = 0.0f;` at the top.

**Try:** declare it, with its `= 0.0f`, just before the code that may set it. The frame and every slot then matched.
