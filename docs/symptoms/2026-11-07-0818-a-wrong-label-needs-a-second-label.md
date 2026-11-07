# A label that disagrees with the real name gets renamed or doubled

Family: tools

**Symptom:** a reference's bytes match, and `try-func.py` still says `?Clone@CTaskSimpleLookAbout@@UBEPAVCTask@@XZ went to
?clone@CTaskSimpleLookAbout@@UAEPAVCTask@@@Z`, or `CPools::ms_pTaskAllocatorPool went to TaskAllocatorPool`. The check wants each part
of the name inside the label, and the comparison is case-sensitive. An entry in `config/aliases/` doesn't help.

**Try:** when `config/functions.csv` and `config/link.txt` don't name the label, rename it through `asm/` and `config/aliases/`, as
was done for `_ZN6CPools21ms_pTaskAllocatorPoolE`, on word boundaries so that `TaskAllocatorPool__allocate` is left alone. When they
do name it, keep it and add a second label for the real name beside it, with its `public` line. Both were needed here, and the
build still matches.

`--accept` can then write an alias from the real name to the old label, and with it the linker's map shows only the old one, so the
next `try-func.py --all` fails with the same message. Delete that line from `config/aliases/`.
