# An else-if chain places a shared return after the first test

Family: flow

**Symptom:** a function with several `return -1.0f` paths: the original puts the shared return block right after the
first test of a branch (later tests jump back to it), ours puts it at the end.

**Try:** write the branch as one `if / else if / else` chain with the other branch in a final `else`.
`CVehicle::HeightAboveCeiling` (6d2600) matched as `if (RC) { if (h < 500) return -1; else if (h < 950) return ...;
else if (h < 1500) return -1; else return ...; } else { ... }`, where early returns, `>=` tests with one shared return
and a result local were 31 to 99 bytes off.
