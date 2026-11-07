# delete[] and delete in one function need `<new>`

Family: calls

**Symptom:** the bytes match, but the comparison says `??3@YAXPAX@Z went to 8213ae before, and to 8214bd here`: the function
calls both `_ZdaPv` and `_ZdlPv`, and `cl` has one name for both.

**Try:** `#include <new>` in the file. `delete[]` then goes to `??_V@YAXPAX@Z`, which `CStuntJumpManager::Shutdown` (`49cbc0`)
needs: it inlines `CPool::Flush`'s two `delete[]` and then `delete`s the pool. This settles what
[new-char-array-calls-plain-operator-new](2026-11-06-1444-new-char-array-calls-plain-operator-new.md) left untested.
