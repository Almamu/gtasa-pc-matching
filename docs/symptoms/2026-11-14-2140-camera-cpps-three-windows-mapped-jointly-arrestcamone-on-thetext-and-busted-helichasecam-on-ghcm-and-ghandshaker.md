# Camera.cpp's three count-fragile functions, mapped jointly: ArrestCamOne on TheText and BUSTED, HeliChaseCam on gHCM and gHandShaker

Folded into docs/decompiling.md#count-fragile-functions on 2026-11-15.

Family: locals

**Symptom:** after a header change, one of `CCam::ProcessArrestCamOne` (518500), `Process_DW_HeliChaseCam` (51a740) and
`Process_DW_CamManCam` (51b120) flips, and a single symbol's window (as earlier notes give them) doesn't explain it.
Two of the three depend on two symbols together. Measured on 5eca68be6 with pads at three places in Camera.cpp: ahead of
`text.h` (moves everything), and in the top-of-file block (moves `gHCM` and the `"BUSTED"` literal only). That is 4,096
compiles. The windows below are numbers mod 64 as `tools/il-dump.py` prints them, and still held on bb0cf1269.
- CamMan: `gHandShaker` (S) at 21-63, nothing else.
- Heli: `gHCM` (H) at 0-2 or 7-19, but only while S is 25 or more. With S at 8-24 the top end is S - 1, and with S at
  0-7 nearly every H matches.
- Arrest: `TheText` (T) and `"BUSTED"` (B) together. T 45-62: B at 0 or 8-62. T 8-44: B at 0 or 45-62. T 63: B at 0 or
  63. T 0: B at 1-63. T 1-7: B at 0 only.

**Try:** read T, S, H and B with il-dump and check them against the map before sweeping. Headers move all four by the
same amount, Camera.cpp's top block moves H and B, and nothing in Camera.cpp moves S, which sits right after the includes
where the DWARF puts it (Camera.cpp:155). On bb0cf1269, B is H - 1, so Arrest and Heli together leave H at 9-19 while T
is 45-62, and at 1 only while T is 8-44. A header change of more than 9 symbols (T 53 to 63) or more than 25 (S past 63)
can't be fixed from inside Camera.cpp. hud.h's `sFilename` (+9) is: T goes to 62, and moving 5 of the top block's
declarations from ahead of `gHCM` to behind it puts H at 17 (all three match).
