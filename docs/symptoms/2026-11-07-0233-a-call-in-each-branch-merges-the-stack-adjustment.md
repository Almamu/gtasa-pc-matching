# A call written in each branch merges the stack adjustment

Family: calls

**Symptom:** both arms of an `if` end with the same call, and the original pops the arguments of the call before it and
of this one in one `add esp` (`call RpGeometryForAllMaterials` / `push esi` / `call [esi + 48h]` / `add esp, 10h`), where
yours has `add esp, 0ch` and `add esp, 4`, and the function is 5 bytes longer. cl had already copied the shared call into
both arms of yours. Seen in `CCustomRoadsignMgr::RenderRoadsignAtomic` (#293), whose `RpAtomicRender` follows the if/else
in Android's source.

**Try:** write the call at the end of each arm, with nothing after the `if`. It then matched.
