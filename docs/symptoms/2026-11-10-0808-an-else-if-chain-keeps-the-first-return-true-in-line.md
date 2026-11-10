# An else-if chain keeps the first return true in line

Family: flow

**Symptom:** two `if (...) return true;` tests followed by a tail call, where the original lays out the first test's `return true` right after it and the second test jumps back to it. Ours puts the shared `return true` at the end. Seen in `CEventScriptCommand::TakesPriorityOver` (`4b0ba0`, #36). Joining the tests with `||`, or nesting them under one `if (m_bAcceptWhenDead)`, came out 20 bytes shorter and laid out differently.

**Try:** `if (a) return true; else if (b) return true; else return CEvent::TakesPriorityOver(otherEvent);` matched.
