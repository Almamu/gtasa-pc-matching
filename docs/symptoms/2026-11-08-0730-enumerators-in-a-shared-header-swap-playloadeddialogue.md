# Enumerators added to a shared header swap PlayLoadedDialogue's loads

Family: registers

**Symptom:** moving the anonymous enum of `CAESound`'s 13 environment flags, and a second one of 3 values, from
`AESoundManager.cpp` into `AESoundManager.h` left the whole build 8 bytes off, all in
`CAEPoliceScannerAudioEntity::PlayLoadedDialogue` (`4e6f60`), which already matched and wasn't changed. At `4e7156` the
original loads `mov ecx, [8c8148h]` / `mov edx, [b7cb84h]` / `add edx, ecx` and stores `edx`. Ours loaded the timer first
(`mov ecx, [b7cb84h]` / `mov edx, [8c8148h]` / `add ecx, edx`). That's `s_nAbortPlaybackTime = unk_8c8148 +
CTimer::GetTimeInMilliseconds();`. It is the same file and kind of swap as `FinishedPlayingScannerDialogue`'s 64-slot
symbol order in docs/decompiling.md, now reached by enumerators in a header the file includes.

**Try:** keep the shared header as it was and declare what the new file needs in that file. With the two flags
`AEPedAudioEntity.cpp` uses declared there, and the header restored, the build matched again (#124). A header edit that
leaves an untouched function a few bytes off is worth checking against this before anything else.
