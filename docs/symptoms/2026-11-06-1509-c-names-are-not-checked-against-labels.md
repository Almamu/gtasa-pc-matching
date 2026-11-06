# C names aren't checked against labels

Family: tools

**Symptom:** a RenderWare C function compiled as `_rwfexist` goes to the label `__RwCheckFileReadable`, and `_rwFileSystemOpen`'s
`__rwFileSystemOpen` to `_Z17_rwFileSystemOpenv`, with no complaint. `try-func.py` only compares names it can parse as
MSVC-decorated C++ (`?Name@Class@@...`), so an undecorated C name passes whatever label it lands on.

**Try:** read the listing of references yourself for RenderWare: every name in it is on you, not only the placeholders.
In `bafsys.c` (#368) they were checked by hand against the asm's `extern`s and the order of the stores.
