# Process_DW_CamManCam flips when a header Camera.cpp reads gains an inline, not by a declaration count

Family: tools

**Symptom:** `CCam::Process_DW_CamManCam` (`51b120`) differs by 109 bytes (its stack slots) after an inline member is added
to a header Camera.cpp includes, as symptom 2026-11-12-0805 says. It isn't a count: in `AnimBlendSequence.h`, adding
Android's `IsFlagSet` (in any place, with `!= 0` or `? true : false`) flips it even when `KeyFramesInBlock` (an inline of ours)
is taken out in the same change; taking out `KeyFramesInBlock` alone, or adding a plain declaration (`void f();`) alone,
leaves it matching. In `PedIntelligence.h` one to eight added declarations of either kind all flip it, and one added inline
with another inline taken out of the same class doesn't.

**Try:** test a header change against the original quickly with `try-func.py src/Game/Core/Camera.cpp 51b120 --symbol
'?Process_DW_CamManCam@CCam@@QAE_N_N@Z'` (copy `deps/compact/gta_sa_compact.exe` over `build/gta_sa.exe` and
`build/gta_sa_original.exe` first if the last build failed); a copy that needs a new inline in such a header (`CPedIntelligence`'s
`GetNumEventsInQueue`/`IsPedStuckInAir`/`GetTaskSecondarySay`, `CAnimBlendSequence::IsFlagSet`) stays in asm. Copies that
only need a `.cpp` change (a getter call where Android has one, a global defined as Android does, a draft compiled in the
matching build) don't touch it.
