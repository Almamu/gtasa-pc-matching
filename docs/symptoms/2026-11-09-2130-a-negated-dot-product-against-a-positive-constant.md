# A negated dot product against a positive constant

Family: floats

**Symptom:** the original has `call dotProduct; fchs; fcomp [0.35]; test ah, 5; jp`. Android's `if (fDot > -0.35f) return false;` gives `fcomp [-0.35]; test ah, 0x41; jne`, with no `fchs`. Seen in `CEventVehicleCollision::AffectsPed` (`4b2ee0`, #36).

**Try:** negate the dot product and flip the test. `const float fDot = -DotProduct(m_vNormal, pPed->GetMatrix().GetForward()); if (fDot < 0.35f) return false;` matched. `fchs` straight after the call, with a positive constant, is the sign of this.
