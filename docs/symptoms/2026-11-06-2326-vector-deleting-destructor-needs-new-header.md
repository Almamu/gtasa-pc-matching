# A vector deleting destructor calls the wrong delete without <new>

Family: classes

**Symptom:** a compiler-generated `??_E` is right but for one call, where `try-func.py` says
`??3@YAXPAX@Z went to 8213ae before, and to 8214bd here`: the array half of it goes to `operator delete`, and the original
goes to `operator delete[]`. Seen on `??_ECPedType@@QAEPAXI@Z` at `608a90`.

**Try:** `#include <new>` in the file. That declares `operator delete[]`, and the same source then matched.
