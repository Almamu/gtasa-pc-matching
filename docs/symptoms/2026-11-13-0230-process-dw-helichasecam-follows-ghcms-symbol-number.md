# Process_DW_HeliChaseCam follows gHCM's symbol number, and a draft's own count differs from the matching build's

Family: locals

**Symptom:** `CCam::Process_DW_HeliChaseCam` (51a740) matched under `try-func.py --flags /DNONMATCHING` but not on
`--accept`: after the line-of-sight search the original reloads `this` into ebx before `curTime` into edi
(`mov ebx, [esp+18h]; mov edi, [esp+44h]`), and ours the other way round (4 bytes).

**Seen:** it depends on the symbol number of `extern CHeliCamSettings gHCM[1];`, mod 64. With N `void zzPadN();` lines
just ahead of the `extern`, matching and draft compiles give the same map: the function matches while gHCM's bucket is
0-2 or 7-19, and not at 3-6 or 20-63. The constants it lets go, from the logging compiler (`constants` lines): 1.0f and 0
(bucket 0), 1 and gHCM, 2, 3, 7, 20 and `gHandShaker`, 100 (36), 56, 16383 (63).

The two compiles number gHCM differently: under `/DNONMATCHING` the drafts ahead of it in Camera.cpp declare their
symbols too, and gHCM was bucket 1 (a match); in the matching build it's 51. So a draft can match in its own compile and
fail on accept, and every draft above gHCM that later matches moves it.

Where Android defines it (just ahead of the function) it's 51; after `CHeliCamSettings`'s class 52; after its methods
it doesn't match either. After `gForceCamBehindPlayer`, ahead of `AvoidTheGeometry`'s statics, it's 14 and the function matches, with room for
7 fewer and 5 more symbols ahead of it: that's where it is, as FAKEMATCH #2103.

Accepting it and `Process_DW_PlaneSpotterCam` also renumbered the guard variables (`$S<n>`) of the function statics
after them (PlaneCam3, CameraColDetAndReact, CopyCameraMatrixToRWCam, CalculateGroundHeight, and HeliChaseCam's own in
the non-matching build): the link then names each one missing, and it takes a row in `config/aliases` with the label
the function's other guard rows have.

**Try:** compare a Camera.cpp draft without `/DNONMATCHING` (a copy of the function outside the `#ifdef`) before
counting it done. If HeliChaseCam flips after a change above line 9100, move gHCM's `extern` so its number is 7-19 again
(`python3 tools/il-dump.py src/Game/Core/Camera.cpp --function '?Process_DW_HeliChaseCam@CCam@@QAE_N_N@Z'`).
