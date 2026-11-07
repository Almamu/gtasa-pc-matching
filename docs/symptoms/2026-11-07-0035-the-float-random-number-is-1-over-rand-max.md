# CGeneral's float random number is rand() / 32767

Family: game

**Symptom:** with Android's `GetRandomNumber() / 2147483648.0f`, `try-func.py` says `data at 858c7c differs: 00000030 against
00010038`. The original multiplies `rand()` by `0x38000100`, without the `& 0xffff` of the integer overload.

**Try:** `GetRandomNumber() * (1.0f / RAND_MAX)`, as `RAND_MAX` is `0x7fff` here. `GetRandomNumberInRange(0.0f, 1.0f)` then folds to
the single `fmul` that `CPopCycle::FindNewPedType` and `UpdateDealerStrengths` have.
