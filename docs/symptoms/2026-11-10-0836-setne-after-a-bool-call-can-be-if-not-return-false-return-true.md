# setne after a bool call can be if (!x) return false; return true;

Family: flow

**Symptom:** the original ends on `call IsAlive; test al, al; pop edi; setne al`, with every earlier `return false` sharing one block. Seen in `CEventInAir::AffectsPed` (`4b0c00`, #36), where `return pPed->IsAlive() ? true : false;` gave the `setne` but put the shared block at the end (73 bytes off).

**Try:** `if (!pPed->IsAlive()) return false; return true;`. cl turns that into the same `setne`, and the shared block then sits after the first test as in the original. Keep Android's `||` of the three task types in the first test, and split the `||` of the later tests. With the first test split into three ifs as well, it was still 42 bytes off. Compare [a returned bool call ending in setne is a ternary](2026-11-10-0726-a-returned-bool-call-as-setne-is-a-ternary.md), where the ternary was the form that matched.
