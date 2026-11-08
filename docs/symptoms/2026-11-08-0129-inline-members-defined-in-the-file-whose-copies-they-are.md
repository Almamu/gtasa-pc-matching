# Inline members defined in the file whose copies they are

Family: classes

**Symptom:** out-of-line copies of a class's members that Android defines inline in its header (constructor, `Clone`,
`GetEventType`...) sit just before another file's functions, and that file's matched code already calls the constructor
out of line through an alias. Here `CEventInteriorUseInfo`'s eight (`674ea0`-`674fb0`), which functions.csv files under
TaskGoTo.cpp, before TaskInterior.cpp's first function at `674fc0`.

**Try:** keep the header's declarations out of line and define the members in that file (TaskInterior.cpp, #52 part 5). All
eight matched, and the callers there (`CTaskInteriorBeInShop::ScanForStuff`) still call the constructor out of line with its
definition above them. Making them inline in the shared header instead risks other files inlining them.
