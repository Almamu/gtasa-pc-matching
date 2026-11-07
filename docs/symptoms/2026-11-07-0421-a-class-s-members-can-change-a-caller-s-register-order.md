# A class's data members can change a caller's register order

Family: classes

**Symptom:** after `CAudioEngine` got its data members (`m_FrontendAudioEntity`, `m_ScriptAudioEntity`,
`m_CollisionAudioEntity`, `m_PedlessSpeechAudioEntity` and the scalars before them), the build stopped matching in
`CAEPoliceScannerAudioEntity::FinishedPlayingScannerDialogue` (`4e6c30`), a file that only calls
`AudioEngine.ReportFrontendAudioEvent`. After the call the original loads `unk_8c8140` into `eax` and the time into `ecx`,
and stores `s_SlotState` before adding them. With the members, cl loads them the other way round and the stores move.
Including the entity headers changes nothing, and nor does one `uint8` pad as big as the members, or giving
`CAudioEngine` Android's empty constructor and destructor.

**Try:** keep the members out of the matching build until it's understood: `AudioEngine.h` declares them only under
`#ifdef NONMATCHING`, for the `CAudioEngine::Initialise` draft. `try-func.py --all` can't catch this while the last
build doesn't match, as it then compares against that build: rerun `build.py` first.
