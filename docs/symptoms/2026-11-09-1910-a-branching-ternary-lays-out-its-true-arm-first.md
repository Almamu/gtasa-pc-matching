# A branching ternary lays its true arm out first

Family: flow

**Symptom:** a pointer-or-zero ternary inside a loop branches, and the arms come in the other order. The original has
`test eax, eax; jne L; mov [esp + N], eax; jmp J; L: sub eax, X; mov [esp + N], eax`: the zero case falls through and
the subtraction is the jump target. Ours has `je` over the subtraction to the zero case. Seen in `CTheScripts::Save`
(`5d4c40`, #219) with Android's `StackPointer = p ? p - ScriptSpace : 0;`.

**Try:** invert the condition: `StackPointer = !p ? 0 : p - ScriptSpace;`, or an `if (p == NULL) ... else ...` in that
order. cl puts the true arm right after the test, and `if (p) ... else ...` gave ours again.
