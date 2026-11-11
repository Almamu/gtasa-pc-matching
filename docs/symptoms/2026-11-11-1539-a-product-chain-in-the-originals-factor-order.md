# A float product chain keeps the order its factors are written in

Family: floats

**Symptom:** a long product of locals, members, globals and a constant where the original multiplies the factors in
another order than ours (in `CVehicle::ProcessBoatControl`'s handbrake drag, 6dccee: time step, fVolumeUnderWater,
m_fMass, -0.1 against ours m_fMass, -0.1, fVolumeUnderWater).

**Try:** write the chain flat, left to right in the original's multiply order: `fForwardSpeed *
pHandling->fSuspensionLowerLimit * CTimer::GetTimeStep() * fVolumeUnderWater * m_fMass * -0.1f` gives the original's
sequence, where Android's `fVolumeUnderWater * (m_fMass * (fForwardSpeed * limit * -0.1f)) * CTimer::GetTimeStep()`
didn't. Brackets round part of the chain put the frame out (bigger by 0x1d) in that function.
