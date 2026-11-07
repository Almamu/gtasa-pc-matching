# A class with placeholder labels accepts in passes

Family: tools

**Symptom:** a constructor whose bytes match fails with `870b48: ?ProcessPed@... went to CTask_870B2C__m1C`, one line per vtable
entry. Labels like `CTask_870AB8__clone` and `__m1C` don't contain the method's name, and the check reads them from the last build's
map, so accepting the entry in the same run doesn't help.

**Try:** accept everything that passes, `build.py`, and repeat: leaf functions first, then clones, then constructors and destructors.
TaskSecondary took four passes. A virtual that won't match holds up its whole class, so give it a second label with the real name,
as in [a-wrong-label-needs-a-second-label](2026-11-07-0818-a-wrong-label-needs-a-second-label.md), and remember that each `--accept`
can write its alias back, so check `config/aliases/` before the last build.
