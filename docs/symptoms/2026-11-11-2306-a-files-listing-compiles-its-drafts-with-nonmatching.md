# A file's listing compiles its drafts with NONMATCHING

Family: tools

**Symptom:** `try-func.py <file>` with no address says a draft `matches`, but `try-func.py <file> <address> --symbol ...`
says it differs once its `#ifdef NONMATCHING` is gone (`_rwFrameSyncDirty` in basync.c: 0x166 bytes against the
original's 0x1b0, as its helper `FrameSyncHierarchyRecurseNoLTM` is a draft that's only declared in the matching build).

**Try:** the listing compiles a row recorded as `nonmatching` with NONMATCHING defined, so only its rows recorded as
matching tell you about the matching build. To see whether a draft would match before touching it, use
`try-func.py <file> <address> --symbol ... --flags /DNONMATCHING`, which records nothing; after taking its `#ifdef` away,
compare it by address without `--flags`, which compiles the matching build.
