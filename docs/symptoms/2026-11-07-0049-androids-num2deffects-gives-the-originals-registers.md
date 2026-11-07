# Android's RpGeometryGetNum2dEffects gives the original's registers

Family: locals

**Symptom:** a function that subtracts and then adds a geometry's 2d effect count (`m_num2dEffects -= ...`, then `+=`) has
the second count's registers swapped: the original has `mov eax, [eax + 18h]` / `mov edx, ds:[g2dEffectPluginOffset]` /
`mov eax, [edx + eax]`, where we had `mov edx, [eax + 18h]` / `mov eax, ds:[...]` (the 5-byte `a1` form) / `mov eax, [eax +
edx]`, and the registers after it moved too. In `CClumpModelInfo::SetClump` (#91) this came with a loop that lost its
alignment padding, and `CAtomicModelInfo::SetAtomic` (`4c4360`, #89) was left a draft for it.

**Try:** `RpGeometryGetNum2dEffects` in `src/Game/Renderer/2DEffect.h` as Android writes it, reading the plugin's pointer
twice (`if (*RWPLUGINOFFSET(...)) return **RWPLUGINOFFSET(...); return 0;`) instead of through a `pData` local. SetClump
then matched, and SetAtomic's draft matches too (`try-func.py ... --flags /DNONMATCHING`). The functions already matched with
the old form still match (`try-func.py --all`).
