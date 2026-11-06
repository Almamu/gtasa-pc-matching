# A byte table read with movzx where the source says movsx

Family: data

**Symptom:** Everything matches but `movsx reg, byte ptr [table]`, where the original has `movzx` from a table in `.rdata`.
Android's source comes from ARM, where `char` is unsigned, so `"..."` or `char[]` there can't tell, and here `char` is signed.

**Try:** Make the table `static const unsigned char x[] = "..."`, which needs no cast at the reads. `EulSafe` and `EulNext` in
`src/Game/Maths/EulerAng.cpp`, which are macros in Android's source, matched this way, and their references resolve to the
tables at `866d9c` and `866d94`.
