# try-func compares against the last build, whatever it was

Family: tools

**Symptom:** `try-func.py` says a function `matches` though its bytes plainly aren't the original's, right after a `build.py` that
ended in `doesn't match`. In `ConvertDataToWorldUnits` (#290), switching to `extern "C" const float` placeholders gave three
`fdiv`s where the original has one reciprocal and three `fmul`s, and try-func still said `matches`.

**Try:** it reads `build/gta_sa.exe`, which a build writes even when it doesn't match, so get `build.py` back to `matches`
before believing (or accepting) anything. `--accept` only refuses after a failed link, not after a build that linked and
differs.
