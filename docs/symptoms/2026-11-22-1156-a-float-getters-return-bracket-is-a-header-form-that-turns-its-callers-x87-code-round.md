# A float getter's return bracket is a header form that turns its callers' x87 code round

Family: floats

**Symptom:** Android's text calls an inline float getter (`Distance / GetRollOffFactor()`, `GetEmittedVolume() + ...`),
libGTASA inlines it on that line, and cl 13 compiles it differently from the original: the getter's load moves ahead of
an `fsqrt`, or the frame grows by 4 (CAESound::CalculateVolume, 4efa10: 73 and 84 bytes off). Reading the member
directly or splitting the statement through a local gets the bytes back, but those are invented forms (#2713, #2814).
`const` on the getter changes nothing (still 73/84 off).

**Try:** bracket the getter's return in the header, `float GetRollOffFactor() { return (m_RollOffFactor); }`: the
bracket is a paren node in every inlined copy (crL R1), and with it Android's own text matches (crY, 2026-11-22: both
getters bracketed, CalculateVolume Android's lines 742-743, whole unit and build match). It is the same header form
#2068 gave AESoundManager.h's GetDistanceFromCamera, GetDistanceFromCameraLastFrame and GetDoppler, and #2242
GetRelativeFrequency, GetRelativePlaybackFrequency and GetListenerVolume, so PC's header looks bracketed throughout (libGTASA's getter columns
are one offset for all of them, bracketed or not here, so its header had none, or wrote `return(x)`). When a tag
replaces a float getter by its member or a local copy, try the bracketed getter before anything else; it costs no
symbol, so no count window moves, but every other inlined copy of the getter must still match (try-func --all).
