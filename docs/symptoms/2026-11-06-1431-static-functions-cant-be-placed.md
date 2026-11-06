# Static functions can't be placed

Family: tools

**Symptom:** `try-func.py src/<unit> <address> --symbol '<decorated>'` says the symbol `isn't in` the file, and the plain
listing leaves it out, for a function declared `static`. Android's `PipelineConstructor` and the other callbacks of
`PipelinePlugin.cpp` are `static`, and `?PipelineConstructor@@YAPAXPAXHH@Z` wasn't found until `static` came off.
`coff.Object.functions()` only takes `EXTERNAL` symbols.

**Try:** drop `static` from the function and mark it as a FAKEMATCH, as linkage doesn't change the bytes: that's what
`PipelinePlugin.cpp` does, under #404, until the tools take static functions.
