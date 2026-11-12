# Data members added to Camera.h flip the pad-tuned functions

Family: tools

**Symptom:** after replacing CCamera's `_pad7c` with `m_uiTransitionDuration` and `m_uiTransitionDurationTargetCoors`
(one extra member, no new functions), the full build stops matching in `CStats::FindCriminalRatingString` (55a210) and
`CPedGroupIntelligence::ComputeScriptCommandTasks` (5f7800); filling `_pad890` with nine CVectors flips other bytes too (file offset 0x431fd on)
instead. Changing Stats.cpp's `struct D<n>` pad (3 to 51) and PedGroup.cpp's (11 to 59) by the same count didn't bring
them back, so data members don't count like the declarations those pads tune.

**Try:** when only drafts use the new members, keep the matching build's header as it was: `#ifdef NONMATCHING` the
members, `#else` the old pad, `#endif` (CCamera::Process, TryToStartNewCamMode and CamControl's members, #26). The
layout is the same either way.
