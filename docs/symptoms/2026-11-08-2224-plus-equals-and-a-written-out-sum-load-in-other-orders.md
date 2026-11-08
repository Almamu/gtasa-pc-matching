# `x += y` and `x = x + y` load their operands in other orders

Family: floats

**Symptom:** a float sum whose operands come out the other way round, `fld [y]; fadd [x]` where the original has
`fld [x]; fadd [y]`, and writing `y + x` instead of `x + y` changes nothing (cl orders the operands itself). Seen in
`CVehicle::PossiblyDropFreeFallBombForPlayer` (`6e07e0`): Android's `vecFirePos += vecOffset` loads the offset first.

**Try:** the other assignment form: `vecFirePos.y = vecFirePos.y + vecOffset.y;` loaded `vecFirePos.y` first and
matched, where `vecFirePos.y += vecOffset.y` (and `vecOffset.y + vecFirePos.y`) didn't. Separately, the `MAX` dot
products of `SpecialEntityCalcCollisionSteps` (`6d0e90`) only got the original's operand order with `m_pMat->GetRight()`
instead of `GetMatrix().GetRight()` (#1162): the wrapper an operand comes through moves the order too.
