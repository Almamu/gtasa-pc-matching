# Class static const floats are read from memory wherever they're defined

Family: data

**Symptom:** the original reads a class's `static const float` (one of Android's `ms_` constants) from its own .rdata
slot, `fld dword ptr [unk_870c20]`, and the source defines the constants at the end of the file "so cl reads them from
memory instead of folding them" (TaskSeekEntity.cpp, #751).

**Try:** define them where Android does. cl 13 doesn't fold an out-of-class `const float` member definition into its
users even when the definition comes first: with CTaskComplexFollowPedFootsteps's and
CTaskComplexFollowLeaderInFormation's constants moved ahead of their users (and to the top of the file as a check), every
matched function in TaskSeekEntity.cpp still reads them from memory and matches (#751). Unlike a file-scope
`static const float`, which needs a `__local_<unit>_<name>` alias row to its label, a class member keeps its decorated
name's alias.
