# A size minus a constant, kept as its own value

Family: order

**Symptom:** the original takes the constant off an argument once (`mov eax, [esp+8] / sub eax, 10h`, first thing in the
function), uses it for a pointer (`add ecx, eax`) and later takes the constant off again (`add eax, -10h`). Ours folds
both into the uses instead: `lea eax, [eax + ecx - 10h]` and `add ecx, -20h`, from
`m_pHeap + (size - sizeof(HeapBlockDesc))` and `size - 2 * sizeof(HeapBlockDesc)` (Android's), or from
`size - sizeof(HeapBlockDesc) - sizeof(HeapBlockDesc)`.

**Try:** a statement of its own, `size -= sizeof(HeapBlockDesc);`, then `m_pHeap + size` and `size - sizeof(HeapBlockDesc)`.
That matched `CMemoryHeap::Init` (`72f180`, #317).
