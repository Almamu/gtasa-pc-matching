# FromSubtract where Android has `a - b` can turn a difference's load order round

Family: floats

**Symptom:** a squared 2D distance's two differences come out y first (`fld [esp + 50h]; fsub [eax + 4]`) where the
original does x first, with the same instructions otherwise. Seen in `CPopulation::AddPedAtAttractor` (614210, #245),
9 bytes off, with Android's `CVector vDiff = effectPos - pPed->GetPosition(); vDiff.z = 0.0f;`. A CVector2D, a
component-wise vector, MagnitudeSqr written out, DotProduct, a reference or a copy of the ped's position and the
subtraction the other way round didn't change it, and `vDiff = ...` or `vDiff -= ...` after a declaration were 290 to
380 bytes off.

**Try:** `CVector vDiff; vDiff.FromSubtract(effectPos, pPed->GetPosition());`. It matched, with nothing else changed.
The same swap didn't help `CPedAttractorManager::IsApproachable` (5ea220), whose difference is in a dot product's
term order rather than the subtraction's: there it was 2 bytes worse.
