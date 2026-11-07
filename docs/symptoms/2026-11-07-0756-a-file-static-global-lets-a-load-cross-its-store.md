# A file-static global lets a load cross its store

Family: order

**Symptom:** the same instructions, with a load through a pointer on the wrong side of a store to a global. In `diPadEnum` and
`noXRef_MultiMonitorRelated` (`win/osw.cpp`) the original loads `RsGlobal.ps->window` and pushes it first, and writes the
global after, where an `extern` global gets its store first.

**Try:** make the global `static` in the file. `cl` knows nothing else can reach a file-static whose address isn't taken, so
the load can move past the store. `unk_c92468`, `multiMonitor` and `GcurSelVM` did it, each with `= -1` or nothing as its
initial value. So which of a function's globals are static shows in the order: in `noXRef_MultiMonitorRelated` the store
to `uiAdapter` stays ahead of the load, and the one to `GcurSelVM` moves after it.
