# try-func won't trust a build that doesn't match

Family: tools

**Symptom:** `try-func.py` says a function matches when it doesn't, as it takes the original's bytes from `build/gta_sa.exe`, and
the last build didn't end in `matches`.

**Try:** nothing, as `build.py` now leaves `build/doesnt-match`: `--accept` refuses until the build matches, and comparing warns.

`--accept` also writes an alias for a callee that's only a draft elsewhere now, as its asm is what links, so the hand-added rows
for that are no longer needed.
