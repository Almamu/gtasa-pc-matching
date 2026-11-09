# The first return false laid out inline, from a final if and return true

Family: flow

**Symptom:** a `bool` function that the original lays out with its first test's `return false` epilogue inline, straight after the test (`je continue; pop edi; xor al, al; ...; ret 4`), with every later `return false` jumping back to it. Its last line is `cmp eax, 0x1f; pop edi; setne al`. Android's `return pPed->GetPedIntelligence()->GetCurrentEventType() != EVENT_GUN_AIMED_AT;` gave `xor ecx, ecx; setne cl; mov al, cl` and put the shared `return false` at the end. Seen in `CEventBuildingCollision::AffectsPed` (`4ad070`, #36).

**Try:** `if (... == EVENT_GUN_AIMED_AT) return false; return true;`. That gives the `setne al`. With Android's three separate `if (...) return false;` tests at the top, it also moves the shared epilogue up after the first one, and that matched. Combining the three tests with `||` left the epilogue at the end.

The sibling `CEventGunShot::AffectsPed` (`4b2cd0`) and `CEventPotentialWalkIntoPed::AffectsPed` (`4ae800`) give only their first test(s) an epilogue of their own, without the registers pushed later. The other returns use the one at the end. Neither separate nor combined tests, a nested body, nor separate locals got that, so they're drafts.
