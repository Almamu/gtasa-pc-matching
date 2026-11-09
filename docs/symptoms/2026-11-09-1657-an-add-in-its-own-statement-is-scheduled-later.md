# An add in its own statement is scheduled later

Family: order

**Symptom:** the same instructions, but the original does one `fadd` of a float expression a few instructions later,
after an unrelated integer setup: after an `idiv` for an array index (`fFrequency = (fRatio * fRange + fMin) *
gfCarriageFrequencyVariations[n % 5]`), or after the `push` and `mov ecx` of the next call (`Frequency = MAX(1.0, d / r)
* 0.5 + 0.75`).

**Try:** the add as a statement of its own: `fFrequency = fRatio * fRange; fFrequency += fMin; fFrequency *= ...[n % 5];`
matched `CAEVehicleAudioEntity::ProcessTrainTrackSound` (`4fa3f0`, 12 bytes off in one statement or with the product's
two factors split only), and `Frequency = MAX(1.0, d / r) * 0.5; Frequency += 0.75;` matched `ProcessVehicleRoadNoise`
(`4f8b00`), whose drafts had tried several spellings of the one statement (#137). `(float)(product) + c` gives the same
order, but the split form needs no cast.
