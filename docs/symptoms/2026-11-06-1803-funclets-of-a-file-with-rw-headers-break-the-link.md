# Funclets of a file with RenderWare's headers break the link

Family: tools

**Symptom:** a function with exception funclets matches in `try-func.py` and accepts, but the link then fails with
``undefined reference to `Microsoft (R) Optimi'`` from its `.x<address>` section, and `llvm-objdump -t` crashes on the
`.ready.obj`. `CDummyObject::CDummyObject(CObject *)` (`59ea20`, #204) does this: `DummyObject.cpp` gets `rwplcore.h`
through `Vector.h`.

**Try:** nothing in the source. `rwplcore.h`'s `#pragma comment (compiler)` and `#pragma comment (user, ...)` leave 286
bytes after the object's string table (`Microsoft (R) Optimizing Compiler Version 13.00.9466`, the `comment:` lines), and
`coff.Object.externalise`, which renames the funclets' table symbol to `_eh_funcinfo_<address>`, appends the new name at
the end of the file but gives it the offset of the string table's end, so the name read is the compiler's banner. It
needs a fix in `tools/coff.py`; until then leave such a function in asm, matched but not accepted.

Fixed in `cd258d9d`: `coff.py` now puts new names at the end of the string table. `59ea20` was accepted after it.
