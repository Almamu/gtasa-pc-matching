# `mov eax, 0Dh` / `add eax, -0Dh` before each return

Family: game

**Symptom:** each return of `CVehicle::FindTyreNearestPoint` (`6d7bc0`) loads a constant from 13 to 16 and then adds -13
(`mov eax, 0Eh` / `add eax, -0Dh`), which `cl` would fold if the source returned 0 to 3 as Android's does.

**Try:** keep the piece type (`COLPOINT_PIECETYPE_FRONTLEFTWHEEL` to `REARRIGHTWHEEL`) in `ReturnVal`, set it in each
branch, and `return ReturnVal - COLPOINT_PIECETYPE_FRONTLEFTWHEEL;` once at the end: the subtraction is tail-duplicated
into each return and matched. Android's DWARF has the `ReturnVal = 13` that its source no longer uses.
