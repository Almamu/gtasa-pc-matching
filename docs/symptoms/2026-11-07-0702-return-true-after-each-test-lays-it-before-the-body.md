# A return true after each test lays it before the body

Family: flow

**Symptom:** `jne L; test byte ptr [eax], 1; jne body; L: mov al, 1; ret 4; body: ...`, so the early `return true` sits ahead of the
body, where ours falls into the body and has `mov al, 1` last. `CTaskComplexUseWaterCannon::ExtinguishFire` (`659840`) showed it.
`if (a && b)`, `if (!a || !b)`, with or without an `else`, nested `if`s and a flag local all put it last.

**Try:** one `if` per test, each with its own return: `if (status != STATUS_PHYSICS) return true; if (!active) return true;`. The
copy of this function inlined into `ControlSubTask` matched with every form, so it says nothing about which one is right.
