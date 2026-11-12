# VC6 folds `n > 1` into the following loop's first test, but not `n >= 2`

Family: loops

**Symptom:** the original tests a count twice in a row, `cmp ecx, 2; jb` and then the loop's first `cmp ecx, 1; jbe`
(`if (n > 1) { ...; for (i = 1; i < n; i++) ... }`), where VC6 gives one test, and registers differ from there on.
`_rpTriListMeshGenerate` (75d530): 337 bytes and 0x14 bytes short.

**Try:** write the test as `n >= 2`: VC6 doesn't see that it implies the loop's `1 < n`, keeps both tests, and 75d530
matched. Android writes `>= 6` / `>= 2` in `_rx_rxRadixExchangeSort` too, so check Android's form of such tests first.
