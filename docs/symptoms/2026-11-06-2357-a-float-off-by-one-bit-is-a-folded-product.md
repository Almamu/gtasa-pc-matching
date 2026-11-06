# A float constant one bit off is a folded product

Family: floats

**Symptom:** `try-func.py` says `data at 87149c differs: 17b7d13a against 18b7d13a`: the code is right, and the constant is off in
its last bit. Seen with `0.0016f` in `CDoor::Process` (`6f4040`).

**Try:** write it as the product it was: `(0.008f * 0.2f)` folds to `3ad1b718`, where `0.0016f` is `3ad1b717`. Android's source had
the two factors. The same goes for `rand()`'s scale in `CGeneral::GetRandomNumberInRange(float, float)`: `38000100` isn't 1/32768
(`38000000`) but `1.0f / RAND_MAX`.
