# An accept can repoint the whole file's 0.0f

Family: tools

**Symptom:** after one `--accept`, `build.py` stops matching in other functions of the same file, each by a 4-byte reference (`fcomp dword ptr [0x858b50]`, `fZero`, now `[0x86f424]`), and the accept's alias diff shows `__real@00000000` changed from `fZero` to another label. Seen accepting `CTaskComplexWalkRoundCar::CreateFirstSubTask` (`658200`, #257): its `dot > min_dot`, with Android's local `const float min_dot = 0.0f`, reads its zero from `86f424` in this file's `.rdata`, and the accept mapped every `0.0f` in `TaskCollisionResponse.cpp` there.

**Try:** give that one zero a global of its own and leave `__real@00000000` alone: `extern const float fConst_86f424 = 0.0f;` is loaded from memory (an `extern const` isn't folded), and the accept aliases `?fConst_86f424@@3MB` to `unk_86f424` instead. Check the alias diff after every accept for a `__real@` line that changed rather than one that was added.
