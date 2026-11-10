# An || in the early returns puts the false block last

Family: flow

**Symptom:** the original lays out a `bool` function's shared `return false` block (`pop edi; xor al, al; ret 4`) in line, straight after the last test, with the `return true` block after it (`jne true`). Ours puts `mov al, 1` in line and the shared `xor al, al` block at the very end, so every early return gets a longer jump. Seen in `CEventPotentialWalkIntoBuilding::AffectsPed` (`4b11d0`, #36), from Android's `if (!pPed->IsAlive() || pPed->m_pAttachToEntity) return false;`, and in `CEventSoundLoud::AffectsPed` (`4b5360`), from `if (pPed->IsPlayer() || !pPed->IsAlive()) return false;`. Changing only the last test (`if (!x) return true; return false;`, a nested `if`, a result local, `else`) didn't move it.

**Try:** give each early test its own `if (...) return false;`, with no `||` among them. That matched `4b11d0` with Android's final `if (pTask && ... == 601) return false; return true;`. `4b5360` also needed its returned compare written as `if (level < 70.0f) return false; return true;`: `return level >= 70.0f;` was 7 bytes longer, and `if (level >= 70.0f) return true; return false;` was 9 bytes off. It's the `return false` side of [one || among early returns](2026-11-07-1733-one-or-among-early-returns-moves-their-shared-block.md).
