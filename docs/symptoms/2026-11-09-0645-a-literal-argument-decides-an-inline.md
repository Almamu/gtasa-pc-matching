# A literal argument decides whether a call inlines

Family: calls

**Symptom:** a big member function with a `switch` on one argument (`CAERadioTrackManager::QueueUpTracksForStation`,
4ea670, 0x2c0 bytes) is inlined at some call sites in the original and called at others, all with the same constant
arguments in the binary (`push 0Ch`, `push 4`). In `TrackRadioStation` (4eac30, #128) Android's
`QueueUpTracksForStation(RS_MP3, &TrackIndex, RADIO_TRACK_TYPE_MUSIC, ...)` inlined at all four sites, where the
original inlines only the one in the `RADIO_TRACK_TYPE_USER` case.

**Try:** pass the variable where the original calls: `QueueUpTracksForStation(Station, ...)` inside
`if (Station == RS_MP3)`. The logging compiler scores a call with the literal `RS_MP3` at `early=4` (go=1: with both
constants its switch and its `Station == RS_MP3` test fold away) and one with `Station` at `early=-1`, go=0, and `cl`
still propagates 12 into the `push` afterwards, so the call looks the same. Matched `TrackRadioStation`,
`CheckForTrackConcatenation` and `Service`, which keep the literal where the original inlines.
