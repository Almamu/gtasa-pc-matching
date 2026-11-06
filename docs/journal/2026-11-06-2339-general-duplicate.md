# 2026-11-06: Two pull requests defined CGeneral's random functions

**Done.** `main` stopped compiling: #530 (FurnishBedroom) and #539 (CDamageManager) each added `GetRandomNumber16`,
`GetRandomNumber` and `GetRandomNumberInRange` to `General.h`, and neither saw the other. Each passed `verify` alone. Took out
#530's copy.

**Learned.** The two forms of `GetRandomNumberInRange` give the same bytes in `InteriorBedroom.cpp`: with #539's alone, the
build matches and `try-func.py --all` has `0 failed`.

**Decided.** Kept #539's, as its comment says it comes from this binary, where its callers subtract from min.
