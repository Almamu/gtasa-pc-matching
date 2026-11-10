# An inline PC's header has out of line, inlined by one caller

Family: calls

**Symptom:** a call (`push 0xbfc90fdb; push 0; push 0; mov ecx, esi; call`) where the original has the body in place:
`if (m_pMat)` copy the position, call `CMatrix::SetRotate` (`59b120`), add the position back, else store the heading
(`mov dword ptr [esi + 0x10], 0xbfc90fdb`). Seen in `CRoadBlocks::GenerateRoadBlockPedsForCar` (`461170`, #54) for
`CPlaceable::SetOrientation`, which `Placeable.h` declares out of line because pickups.cpp, TaskPolice.cpp and cheat.cpp
call its copy at 439a80. The extra call is also why the frame was 12 bytes smaller and every stack offset moved.

**Try:** write the body out at the call, marked FAKEMATCH (#1279). Copy the position with `CVector vec =
pNewPed->GetPosition();`: inside `if (pNewPed->m_pMat)` its ternary folds and the three floats load straight off the
matrix, as in the original, while `m_pMat->GetTranslate()` gives a `lea` and three loads through it.
