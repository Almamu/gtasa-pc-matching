# 2026-11-14: camr, the three closest Camera.cpp drafts

**Done**
- 512b10 CCam::Process_AttachedCam (4 bytes, the two x terms) and 5105c0 CCam::Process_M16_1stPerson (8 masked
  instructions) measured with the logging compiler's commute lines. Both drafts' comments record the numbers. Neither
  matches, and there's no code change.
- 512b10: the gap between the two sums' operator+= `this` temporaries is 4 for any count of locals, and the original
  needs 0 mod 8, so locals can't fix it (symptom 2026-11-14-1045). solo33's 5-int reading was the wrong way round: with 5
  ints the second sum is the original's and the first isn't.
- 5105c0: the original calls SniperZoomIn after SniperZoomOut returned true if the wheel moved, so the DWARF's
  bZoomOut/bZoomIn fit as locals with the same code (+2 numbers). With 2 more valued locals the beta blend and the bump's
  Vert product are the original's, but the frame moves. So the original's extra symbols are something else.

**Left**
- 51b850 Process_DW_BirdyCam: not started (no time).
- 512b10: find what gives 4 more (or fewer) temporaries between the sums. 5105c0: what numbers fRate/fAngTime past the
  pool without moving the frame, the alpha spill, tv2209 0 mod 4.

**Tools**
- A logging compile of Camera.cpp cut after the function under study (lines 1..N) takes ~7 s against ~33 s for the whole
  file, and C2's numbers are per function, so they're unchanged.
