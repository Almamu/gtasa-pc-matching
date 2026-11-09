# The same product in both arms of an if

Family: floats

**Symptom:** the original multiplies a vector by a constant in each arm of an if (`fld [esi+984h]; fmul [0.5]` three
times, and the same with 5.0 in the other arm), with the sum's components left on the FPU where they join, where
Android sets a float in the if and multiplies once after it (CCamera::UpdateSoundDistances, 515bd0).

**Try:** write the whole expression in each arm: `if (...) ScanStart = GetPosition() + m_cameraMatrix.GetForward() *
0.5f; else ScanStart = GetPosition() + m_cameraMatrix.GetForward() * 5.0f;`. A temporary vector per arm, a ternary on
the vectors, and an if/else on the float all spilled components to the stack.
