# Parentheses round a product move the x87 scheduling

Family: floats

**Symptom:** the same instructions as the original, but an `fadd` or `fstp` of a float expression comes one or two integer
instructions later (after a `mov cx, [esi + 0xe0]`, a `push`), at the end of a function that passes the result straight to
a call. Seen in `CAEVehicleAudioEntity::ProcessDummyTrainEngine` (`500710`, #137) for `fRatio * fEngineFrequencyRange +
fMinEngineFrequency`, `ProcessDummyGolfCart` (`501270`) for `fRatio * AE_GOLFCART_FREQ_RANGE + AE_GOLFCART_MIN_FREQ`, and
`ProcessDummyBicycle` (`4ffdc0`) for the sprocket's volume and frequency.

**Try:** put the product in parentheses: `(fRatio * fEngineFrequencyRange) + fMinEngineFrequency`, and for the bicycle
`(20.0f * AudioLog10(LinearSprocketVolume)) + m_fEventVolume + VOL` with `(RANGE * fRatio) + MIN`, matched with nothing else
changed. Statement order, operand order, locals and the other parenthesisations tried left it as it was. It didn't help
the jets' calls (`ProcessPlayerJet`, `ProcessDummyJet`), whose int ops are the ones that move, nor `ProcessAIHeli`.
