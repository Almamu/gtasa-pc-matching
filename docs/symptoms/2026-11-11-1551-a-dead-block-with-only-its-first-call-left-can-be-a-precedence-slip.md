# A dead block with only its first call left can be a precedence slip

Family: flow

**Symptom:** Android has `if (a->Virtual() == X && (counter & 0xf) == 0) { ...; return new ...; }`, and the original
keeps only the virtual call (its result dropped) and nothing of the block, though the exception info still counts the
`new`'s state. Seen in `CTaskComplexGangLeader::ControlSubTask` (662370, #1036).

**Try:** Android's text without the parentheses round the mask: `counter & 0xf == 0` is `counter & (0xf == 0)`, so
`counter & 0`, always false. cl keeps the call for its side effects, drops the rest, and still numbers the dead `new`'s
state: it matched with the whole Android block in place. cl 13 gives no warning for it at the build's level.
