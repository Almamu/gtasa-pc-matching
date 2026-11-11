# An object's COMDAT selection tells the file's own functions from the inline copies it carries

Family: tools

**Seen:** with `/Gy`, `cl` puts every function in a COMDAT section. The section's selection in its symbol's aux record
is `NODUPLICATES` (1) for a function the file defines and `ANY` (2) for an inline from a header, a compiler-generated
destructor or a template instance. So the build's objects say which matched functions are a file's own code, without
going by names.

**Checked:** for each matched copy (`ANY` in its source's object), the file of the first `NODUPLICATES` function after it
in `.text` emits that copy for 3411 of 3553 copies whose next real function is recorded. Most of the 142 others are a
file's own `??_G`/`??1` after its code (`??_GCBuilding` at `404130`), or copies our sources don't use yet.

**Use:** to tie an unreferenced copy to a file
([the run rule](2026-11-11-0741-a-run-of-copies-belongs-to-the-code-after-it.md)), take the first `NODUPLICATES`
function after it, check that its file emits the copy, and that no file before it in `.text` emits it too, as the linker
keeps the first object's copy.
