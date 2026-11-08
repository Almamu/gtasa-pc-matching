# A store two arms share, kept twice

Family: flow

**Symptom:** the same store (`mov [ecx + 0b4h], edx`) is in two arms, each with its own `jmp` to the code after them,
where yours has one copy that the other arm falls into, and the function is short. Android's `if (a) x = v; else { if (v
== 0) y = z; z = v; }` gave the shared store in `CPedIntelligence::SetPedDecisionMakerType` (`600b50`, #55), 0x4a bytes
against 0x60.

**Try:** an `else if` chain with the store written out in each arm: `if (a) x = v; else if (v == 0) { y = z; z = v; } else
z = v;`. It matched.
