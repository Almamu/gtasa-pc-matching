# A header inline can be checked with a throwaway caller

Family: tools

**Symptom:** a header gains an inline from Android (`CRGBA::operator=`) whose out-of-line copy in the binary belongs to
another file's run of used inlines (`_ZN5CRGBAaSERKS_` at `463370`, before `script.cpp`), so the file being worked on doesn't
emit it and `try-func.py` can't compare it.

**Try:** add a caller to the end of the `.cpp` for a moment (`void TmpUse(CRGBA *a, CRGBA *b) { CRGBA c; CRGBA d; d = *b; *a
= d; }`), compare the inline at its address without `--accept` (`try-func.py src/Game/Renderer/color.cpp 463370 --symbol
'??4CRGBA@@QAEAAV0@ABV0@@Z'` matched), then take the caller out. Nothing is written to `config/` without `--accept` or
`--draft`. The body is then known good for whoever decompiles the file that really emits it.
