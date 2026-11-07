# A call to a label with the wrong name needs the callee compiled first

Family: tools

**Symptom:** a function's bytes all match, and `try-func.py` still says `+178: ?GetForward@CPlaceable@@QBE?AVCVector@@XZ went to
CPlaceable__getTopVector`. The label isn't a placeholder, so its name has to agree, though the asm plainly is `GetForward` (a
copy of the matrix's second row, or `-sin` and `cos` of the heading). Seen in `cBuoyancy::ProcessBuoyancy` (`6c3ef0`).

**Try:** make the callee a header inline as Android has it, and accept that address from the file that calls it: `try-func.py
src/Game/Vehicles/Floater.cpp 41ccb0 --symbol '?GetForward@CPlaceable@@QBE?AVCVector@@XZ' --accept`. `cl` doesn't inline it, so the
file has a copy. After a build the caller compares clean. `GetForward` had to be `if (m_pMat) return ...; return ...;` rather than
Android's `?:`, which gives it a frame.
