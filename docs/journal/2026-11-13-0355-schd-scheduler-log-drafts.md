# 2026-11-13: scheduler-log pass over scheduling drafts (schd)

**Done:** read the logging compiler's `sched` and `x87` lines (#2107) for the scheduling drafts. Matched
`CAEAudioHardware::sub_4d8490` (4d8490, statement order of the buffer description) and
`CSprite2d::DrawCircleAtNearClip` (727d60, two fewer bracket pseudo-instructions). `CVehicle::ProcessBoatControl`
(6dbce0) went from 16 to 4 bytes the same way; its last difference is the Skimmer's x term, which follows the
valued-locals count (4 or 12 more). Notes on what the log showed went to the top of the comments of
HandleFootstepEvent (4e13a0), AddAudioEvent (506800), Set4Vertices2D (70e1c0), CarWindscreenShatters (71c2b0) and
DrawSubtitles (58c250).

**Learned:** see the two symptom files of the same time. The main one: the scheduler works in regions of 80
instructions cut from a block's start, bracketed float arithmetic adds `#615` pseudo-instructions that count towards
them, and that is one way redundant brackets change code far from where they are. RenderHeatHaze (4a1940) isn't an
x87 spill: its two differences are commutative operand order against cl's CSE temporaries, decided in the IL.
HandleFootstepEvent's merged call has `mov ecx` between the pushes in block order before scheduling (a tie the log
shows), so the cause is in how the merged block is built. AddAudioEvent's store waits two cycles with nothing else
issuing: the unit model, not logged yet.

**Next:** for capped blocks near a difference (DrawSubtitles has one, CarWindscreenShatters five), search pairs of
bracket changes rather than single ones. Logging the scheduler's units (`dword_1089565c`) would explain AddAudioEvent.
The worktree's `build/logging-cl/BIN` copy can be stale even with the right timestamp: delete it if `sched` lines are
missing.
