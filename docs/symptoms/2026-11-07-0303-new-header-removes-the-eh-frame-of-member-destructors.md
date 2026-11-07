# Members whose inline destructors only `delete[]` need `<new>` for a frameless destructor

Family: classes

**Symptom:** `CText::~CText` (`6a0140`) compiles with an `fs:[0]` frame and a state number around each member, where the
original has plain code and no table. Its members' destructors inline to `Unload`, which only `delete[]`s.

**Try:** `#include <new>` in the file, which declares the array `operator delete` as not throwing, so nothing in the
destructor can unwind. `throw()` on the member destructors gives the same bytes, but Android's have none. The out-of-line
`??1CKeyArray` and `??1CData` (`69f510`, `69f640`) are still emitted with no callers, in both forms.

The opposite lever to [delete-array-needs-new-in-the-file](2026-11-06-2348-delete-array-needs-new-in-the-file.md), same header.
