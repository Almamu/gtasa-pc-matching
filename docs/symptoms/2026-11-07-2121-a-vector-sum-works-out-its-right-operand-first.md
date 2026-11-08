# A vector sum works out its right operand first

Family: order

**Symptom:** a `CVector` sum of a member and a scaled vector, such as a position 50 frames ahead, loads the entity's
`m_pMat` and picks the position before multiplying the move speed (`mov eax, [esi + 0x14]; test eax, eax` first), where
the original multiplies first (`fld [esi + 0x44]; fmul [50.0]`...) and only then tests `m_pMat`. In
`FindHeightForVerticalAngle` (422e10), Android's `50.0f * pPlane->m_vecMoveSpeed + pPlane->GetPosition()` gave ours.

**Try:** the operands the other way round, `pPlane->GetPosition() + 50.0f * pPlane->m_vecMoveSpeed`: `cl` works out the
right operand of the inlined `operator+` first, so whichever comes last in the source is computed first. It matched at
once. The same goes for which operand of each sum is loaded: `CCarCtrl::FireHeliRocketsAtTarget` (42b270) loads the
position's x and the forward vector's y and z first only as `m_pMat->GetForward() + GetPosition()`.
