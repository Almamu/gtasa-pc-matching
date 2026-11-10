# A new member in a shared class moves another file's registers

Family: classes

**Symptom:** a member added to `CVector` in `Vector.h` for one file broke two functions in other files that never use it.
An inline `FromCross` changed `CAEPedSpeechAudioEntity::LoadAndPlaySpeech` (4e4840) and
`CAEPoliceScannerAudioEntity::PlayLoadedDialogue` (4e6f60). The declaration alone, at the top of the class or at the
end, still swapped `ecx` and `edx` in `PlayLoadedDialogue` (`mov ecx, [CTimer::m_snTimeInMilliseconds]` against the
original's `mov ecx, [unk_8c8148]`). `try-func.py` on the function said "matches", as it compares against the last build,
and that one didn't match. Only `build.py` showed it, in both exes.

**Try:** keep shared headers as they are, and write what one file needs in that file. Here the drafts that inline the
cross product use a file-local `inline void FromCross(CVector &out, const CVector &a, const CVector &b)`, which gives the
same code. The PC's member copy (70f890, thiscall with `ret 8`) stays in asm. After any header change, run `build.py`
before trusting `try-func.py`.
