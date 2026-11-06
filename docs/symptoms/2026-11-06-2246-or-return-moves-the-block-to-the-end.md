# An or with a return moves its block to the end

Family: flow

**Symptom:** a block that's in line in yours comes after the rest of the function in the original, or the reverse, with no
change in what it does.

**Try:** Look at the condition's shape. Measured on 13.00.9466 with a small test, at `/O2 /Gy /GX /MT`. `if (a || b) { one();
return; } two(); three();` lays out two, three, then one last. `if (a && b) { one(); return; }` keeps one in line, and so
does `if (a || b) { one(); }` with no `return`. In a loop, `if (pick(i)) { one(); return; }` lands after the code that
follows the loop.
