# A copy loop that cl pads to 16 bytes and the original doesn't

Family: loops

**Symptom:** in `CCollisionData::Copy` (`40f120`), with Android's body, two of the eight copy loops get a `jmp` over `lea ecx, [ecx]` to
put their head on a 16-byte boundary, while the original goes straight into them: the sphere loop
(`for (i = 0; i < m_nNoOfSpheres; i++) m_pSphereArray[i] = cCol.m_pSphereArray[i];`, a `rep movsd`) and the triangle one
(two `mov`s of 8 bytes). The original pads its other loops just as cl does (`lea esp, [esp]`, `mov edi, edi`), at the
same offsets, and everything else in the function's 0x470 bytes is the same.

**Try:** nothing found yet. It was left a draft (#14).
