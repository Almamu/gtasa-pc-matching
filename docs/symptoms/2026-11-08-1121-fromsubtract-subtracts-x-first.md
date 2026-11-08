# FromSubtract gives x, y, z where operator- doesn't

Family: floats

**Symptom:** a distance test keeps the difference on the FPU stack with no stores, and the original subtracts x, then y,
then z (`fld [esi+10h]; fsub [eax]; fld [edx+4]; fsub [eax+4]; fld [edx+8]; fsub [eax+8]`) and squares z, y, x, where
Android's `CVector vDiff = m_vFleePos - m_pFleeEntity->GetPosition();` (or `vDiff = ...` as an assignment, or the
expression written into the test) starts from z. Seen in `CTaskComplexFleeEntity::ControlSubTask` (65bbb0) and
`CTaskComplexSmartFleeEntity::ControlSubTask` (65c780), #258.

**Try:** `CVector vDiff; vDiff.FromSubtract(m_vFleePos, m_pFleeEntity->GetPosition());`, which the game uses all over
(162 times in Android's source). Both matched. It also matches `CTaskComplexFleePoint::CreateNextSubTask` (65d150) in
place of the `CVector vDir; vDir = a - b;` that #873 marks as a FAKEMATCH. It didn't fix the z, x, y order in
`CTaskComplexSmartFleePoint::ControlSubTask` (65c1e0), where the threshold's square is stored to the stack first.
