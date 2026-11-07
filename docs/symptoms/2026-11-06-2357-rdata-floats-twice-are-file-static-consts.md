# The same float twice in `.rdata` is a file-static `const`

Family: data

**Symptom:** a function reads a constant through `mov eax, [addr]` / `mov [esp+N], eax` where ours has `mov dword ptr [esp+N], imm`,
and the value sits in `.rdata` more than once, among neighbours only that source file reads. `CDoor::Process` (`6f4040`) has 0.97
at `87230c` and `872318` and 0.98 at `872310` and `87231c`, in a run of 15 floats from `872304`, 0.0 included. Literals can't do
that: the linker folds them into one `__real@` each.

**Try:** `static const float` at file scope, one per address, used where the original reads each. `cl` keeps those in `.rdata`
and reads them, so `float fRate = flt_87231c;` gives the `mov` pair. The tool's comparison files them under
`__local_<file>_<name>`, so two with one value can't collide the way two addresses of one `__real@` would. The names are
placeholders, as nothing says what they were called.
