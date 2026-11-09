# An out-of-line CVector product shows its operand order

Family: calls

**Symptom:** a vector product that `cl` didn't inline calls the wrong overload: ours pushes `0.3f` before the vector's
address (`operator*(const CVector &, float)`, `40fec0`), the original pushes the address first and calls
`operator*(float, const CVector &)` (`40fe90`, label `CVector__Scale`). Seen in
`CTaskSimpleCarSetPedOut::PositionPedOutOfCollision` (`6479b0`, #255), where Android has
`GetTranslate() += GetForward() * 0.3f;` and the same function's `-=` with the same product was inlined.

**Try:** write the scalar first, `pPed->GetMatrix().GetTranslate() += 0.3f * pPed->GetMatrix().GetForward();`, which
matched. When the product is inlined both orders give the same code, so only a call tells you which one the source had.
