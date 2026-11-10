# An inline callee's body lets a value live across the call

Family: calls

**Symptom:** after a call that takes a local by `const &`, the original goes on using a value it kept from before the
call (`fst [esp + 24h]` of the z it just computed, then `fld [esp + 10h]` for the compares after the call), where yours
reads the local's field back from memory after the call, and the frame and registers around it differ. Seen in
`CAutomobile::UpdateMovingCollision` (`6a1460`, #273): `CompressTranslationVector(cv, vecTempVertex)` and then
`if (vecTempVertex.z > fMaxMovedColZ)`.

**Try:** give cl the callee's body. `CompressTranslationVector` was declared in `CompressedFloat.h` and defined out of
line in `FileLoader.cpp`; made an `inline` in the header, as Android's is, the call stays a call (to the same
out-of-line copy, which `FileLoader.cpp` still emits before its functions) but cl knows it doesn't write the vector, and
the function went from 1214 bytes off to matching (with three other fixes). A call to an out-of-line copy whose body
isn't in sight is the thing to look for.
