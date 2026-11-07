# A string global from another file fails the name check

Family: tools

**Symptom:** `try-func.py` says `?TopLineEmptyFile@@3PADA went to aThisFileIsNotV` with every byte right. A global defined in the same
file is compared as data, but one that's only declared is compared by name against the asm's label, and an `a...` label isn't a
placeholder to it (`PLACEHOLDER` in `tools/try-func.py`).

**Try:** declare it under the label's name, with a comment: `extern char aThisFileIsNotV[27];` in `ControllerConfig.cpp`, for what
`PCSave.cpp` defines as `TopLineEmptyFile`.
