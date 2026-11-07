# try-func passes delete where the original has delete[]

Family: tools

**Symptom:** `--accept` takes a function that calls `??3@YAXPAX@Z`, and the build then says `2 bytes differ`, at that call.

**Try:** `#include <new>` first in the file, as in
[delete-array-needs-new-in-the-file](2026-11-06-2348-delete-array-needs-new-in-the-file.md). `CVehicleModelInfo::ConvertAnimFileIndex`
(`4c76d0`) calls `_ZdaPv`, which is a `jmp` to `_ZdlPv`, and `try-func.py` reported `??3@YAXPAX@Z -> 8214bd _ZdlPv` and a match, with
the original's call going to `8213ae`. So a function with only one of the two isn't caught there, and only the build shows it.
