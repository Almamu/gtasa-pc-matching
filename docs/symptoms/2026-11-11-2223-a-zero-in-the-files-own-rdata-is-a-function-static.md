# A zero in the file's own .rdata is a function-local static const

Family: data

**Symptom:** the code matches but `--accept` refuses: the file's row has `__real@00000000` as `fZero` (858b50), and this
function's `0.0f` goes to an address in the file's own `.rdata` block (`fcomp dword ptr [unk_86f420]`). Seen in
`CTaskComplexWalkRoundObject::CreateFirstSubTask` (`657380`, #257), whose `dot > 0.0f` reads 86f420.

**Try:** a `static const float` inside the function (`static const float min_dot = 0.0f;`, Android has a local
`min_dot`): cl reads it from its own address, and `--accept` aliases
`__local_src_<unit>_?min_dot@?7??<function>@4MB` to the label, so the file's other `0.0f`s keep `fZero`. A file-scope
`extern const float` (as `CTaskComplexWalkRoundCar::CreateFirstSubTask` has for 86f424, the same test) gives the same
bytes, but the local static is the natural form. See also
[an-accept-repoints-the-files-zero-constant](2026-11-10-0146-an-accept-repoints-the-files-zero-constant.md).
