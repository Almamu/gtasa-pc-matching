# A switch, not an if chain, when the unwind funclets are in another order

Family: classes

**Symptom:** the code compares the same, but the unwind funclets' order differs from the original's (try-func lists
"$L... is at X, the original's at Y" for each), and the original tests the value with `sub eax, 0; je; dec eax; jne`.
Seen in `CGangWars::TellGangMembersTo` (`444530`, #42), where Android has `if (ToDoWhat == 0) ... else if (ToDoWhat == 1)`
with a task and a `CEventScriptCommand` in each arm.

**Try:** `switch (ToDoWhat) { case 0: ... break; case 1: ... break; }`. cl lays the cases out with case 1 first and the
funclets follow that layout; with the switch they came out in the original's order.
