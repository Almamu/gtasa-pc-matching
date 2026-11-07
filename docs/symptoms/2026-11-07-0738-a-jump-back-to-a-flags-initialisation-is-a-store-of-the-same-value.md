# A jump back to a flag's initialisation is a store of the same value

Family: flow

**Symptom:** one path of a loop's body jumps to the instruction before the loop's head that initialises a flag (`mov byte
ptr [esp + 0x13], 0`), where ours jumps to the head itself, a few bytes later. In `CCutsceneMgr::LoadCutsceneData_preload`
(#106) the `extracol` case's `iExtraCol == 0` path did that, inside `if (bFoundExtraCol == false)`.

**Try:** give that path a store of the value the flag is known to have, here `else bFoundExtraCol = false;`. `cl`
cross-jumps a path that ends with the same store as the block before the loop head, so the original has a store there,
though Android doesn't. Declaring the loop's other variable first (`loadState`, then `bFoundExtraCol`) was needed too, so
the initialising store is the last instruction before the head. It's marked as a FAKEMATCH (#887), as the original may set
the flag some other way.
