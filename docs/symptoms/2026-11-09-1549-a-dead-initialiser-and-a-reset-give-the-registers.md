# A local both initialised at the top and reset later gets other registers

Family: locals

**Symptom:** two float locals passed to the same calls (fDriveForce and fFriction in `CAutomobile::ProcessControl`,
6b1880) get edi and ebp the other way round from the original; their declarations' places and order change nothing.

**Try:** declare the one at the top with an initialiser and assign it again where it's needed: `float fDriveForce =
0.0f;` before fFriction at the top and `fDriveForce = 0.0f;` before the engine test. The top store is dead and leaves no
code, but the registers come out right (with only the top one it costs a slot and a store; with no initialiser at the
top nothing changes). #273.
