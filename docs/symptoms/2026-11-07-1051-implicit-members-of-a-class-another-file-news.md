# A class's implicit constructor and destructors can sit in the file that news and deletes it

Family: classes

**Symptom:** `CWanted`'s constructor (`56f870`), destructor (`56f200`) and scalar deleting destructor (`56f850`) are
filed under `Wanted.cpp` but sit among `player.cpp`'s functions, and `CWanted` declares none of them: its
`CAEPoliceScannerAudioEntity` member has a constructor and a destructor, so they're implicit.

**Try:** compile them from the file that uses them. `player.cpp`'s `CPlayerPedData::AllocateData` (`new CWanted()`) and
`DeAllocateData`/`~CPlayerPedData` (`delete m_pWanted`) make `cl` list `??0CWanted@@QAE@XZ`, `??1CWanted@@QAE@XZ` and
`??_GCWanted@@QAEPAXI@Z`, and all three matched there with no declaration added to `Wanted.h` (#50).
