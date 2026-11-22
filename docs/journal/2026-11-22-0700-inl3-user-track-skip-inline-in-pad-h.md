# 2026-11-22: #3751 (inl3) CPad::UserTrackSkipButtonJustPressed inline in Pad.h, paid with Android's Pad.h declarations

**Done:** CPad::UserTrackSkipButtonJustPressed (PC only) is an in-class body in Pad.h rather than a Pad.cpp function.
The original has it at 4e7f20 among AERadioTrackManager.cpp's inline copies (4e7ee0-4e7f70), right ahead of that
object's own functions, and its one caller in the exe is AERadioTrackManager.cpp's (4ebe20). So AERadioTrackManager.cpp
is now the first object with its copy, and its matched and label rows moved from Pad.csv to AERadioTrackManager.csv.
Pad.cpp's run no longer stretches from 4e7f20 to 541e50.

The body cost ControllerConfig.cpp's 52fe10 and train.cpp's 6f8170 their windows. After the move, `count-windows.py
--shifts -20:20` gave 52fe10 -3..-1, +3..+15 and +17..+20, and 6f8170 every shift but 0. It's paid with three bodiless
declarations from Android's Pad.h and libGTASA's DWARF, +3:
- `ProcessPCSpecificStuff()` (Android's :276). Pad.cpp's nullsub_330 at 53fb40 is its body, still under the
  placeholder name;
- `DisableControlsFadeOut()` and `EnableControlsFadeOut()` (:501-502), which no libGTASA unit defines.

Camera.cpp, ControllerConfig.cpp, Init_overlay.cpp, Stats.cpp, streaming.cpp and train.cpp all match. `link7.py
--compare` on main 312cf197d: COMDATs from another object went from 311 to 138, and functions out of place stayed at 897.
No byte changed, and every gate passed.

**Learned:** a window with a one-shift hole, such as 6f8170's at 0 here, is paid by any backed declaration at all. The
pick is set by the other units' windows.

**Next:** CPools::Save and Load (#3751, inl3's second pull request), and the bank loaders (no move; see
[symptom](../symptoms/2026-11-22-0700-the-bank-loader-object-sorts-where-aepcbankloader-cpp-would-not-where-aebankloader-cpp-would.md)).
