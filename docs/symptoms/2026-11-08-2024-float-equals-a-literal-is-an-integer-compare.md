# A float compared equal to a literal is an integer compare

Family: floats

**Symptom:** the original compares a float member with a constant by `mov eax, [esi + 72ch]` / `cmp eax, edx`, with
`mov edx, 3F800000h` hoisted earlier, where yours has `fld` / `fcomp` / `fnstsw` against a constant in memory. Seen in
`CBike::ProcessControl` (`6b9250`, #274), four times in a row on the same member, `m_aRatioHistory[3]`.

**Try:** compare with the literal, `m_aRatioHistory[3] == 1.0f`: cl compares the bits for `==` against a non-zero
literal. A `static const float` of the same value (`BILLS_EXTENSION_LIMIT`) is loaded and compared on the FPU instead.
The four compares are in the original as written, so the source repeats the test four times.
