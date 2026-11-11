# An inline PC's header has out of line, inlined by one caller

Family: calls

**Symptom:** a call (`push 0xbfc90fdb; push 0; push 0; mov ecx, esi; call`) where the original has the body in place:
`if (m_pMat)` copy the position, call `CMatrix::SetRotate` (`59b120`), add the position back, else store the heading
(`mov dword ptr [esi + 0x10], 0xbfc90fdb`). Seen in `CRoadBlocks::GenerateRoadBlockPedsForCar` (`461170`, #54) for
`CPlaceable::SetOrientation`, which `Placeable.h` declared out of line because pickups.cpp, TaskPolice.cpp and cheat.cpp
call its copy at 439a80. The extra call is also why the frame was 12 bytes smaller and every stack offset moved.

**Try:** give the header Android's inline body. cl inlines it in some callers and calls its copy in others, and each
caller does what the original does, so the copy stays at 439a80 (cheat.cpp's) and roadblocks.cpp's call is the body
again. Copy the position with `CVector vec = GetPosition();`: inside `if (m_pMat)` its ternary folds and the three
floats load straight off the matrix, as in the original, while `m_pMat->GetTranslate()` gives a `lea` and three loads
through it. A header change can flip a pad count (PedGroup.cpp's, #1602), so run the full build.

**Also (#1319):** `CCheat::ActivateCheat`, inlined twice by `CSimpleVariablesSaveStructure::Extract` (5d1ea0) and called by
the script handlers in script7.cpp and script13.cpp. With Android's inline body in cheat.h the copy at 438370 is still
cheat.cpp's, the handlers still call it, and the full build still matches.
