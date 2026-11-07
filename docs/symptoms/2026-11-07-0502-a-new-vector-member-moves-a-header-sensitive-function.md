# A new member of CVector stopped a function in another file matching

Family: tools

**Symptom:** with `void Set(float, float, float)` added to `CVector` in `Vector.h`, `python3 tools/build.py` no longer matched, at
`CAEPoliceScannerAudioEntity::FinishedPlayingScannerDialogue` (`4e6c30`), 70 bytes, though `Heli.cpp`'s own functions all compared
clean. That function's registers depend on what's declared before it (#693). The same comparison after taking the member out
matched, so a shared header's new inline can break what a compare of your own file won't show.

**Try:** run the whole build after adding to `Vector.h`. Here an inline in the one source file that needs it stood in for the member,
as `InitHelis` and `AddHeliSearchLight` don't match without an inline at all (#791).
