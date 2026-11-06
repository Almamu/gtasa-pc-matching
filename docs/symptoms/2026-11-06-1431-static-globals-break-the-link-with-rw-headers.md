# Static globals break the link in a file with RenderWare's headers

Family: tools

**Symptom:** every function compares clean, but `build.py --link-only` fails with `undefined reference to 'Microsoft (R)
Optimizing Compiler Version 13.00.9466'` at each reference to a `static` global, as with `static RwInt32 gPluginOffset = -1;`
in `PipelinePlugin.cpp`, which includes `rwcore.h`. `rwplcore.h` has unconditional `#pragma comment(compiler)` and `#pragma
comment(user, ...)` lines, and cl writes those strings after the string table, past the size it declares (340 declared, 626
bytes to the end of the object). `coff.Object.externalise()` gives the `__local_...` name an offset from the declared size,
while `save()` appends it at the end of the file, so the name reads as the compiler string.

**Try:** make the global non-static and mark it as a FAKEMATCH (#404), until the tools put the new names where the string
table really ends. Files without RenderWare's headers aren't affected.

**Fixed:** `save()` now puts the new names where the declared string table ends (the "Per-object names for compiled
constants" pull request), as string literals in RenderWare's files went the same way and now link. #404's globals should
link as `static` too, though that hasn't been tried.
