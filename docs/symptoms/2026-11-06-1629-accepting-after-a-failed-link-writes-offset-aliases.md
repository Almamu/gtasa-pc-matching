# Accepting after a failed link writes offset aliases

Family: tools

**Symptom:** `try-func.py --accept` reports a reference as `__rxHeapInitialSize -> 8e2698 unk_8e2694 + 4` though the asm
has a label `__rxHeapInitialSize` at that address, and writes `__rxHeapInitialSize,unk_8e2694 + 4` to `config/aliases/`.
The `build.py` before it had failed to link, so the labels it reads came from a link that didn't finish.

**Try:** get `build.py --link-only` to end in `matches` before accepting anything, then accept again: the same function gave
`__rxHeapInitialSize -> 8e2698 __rxHeapInitialSize` and no alias. Delete the rows the bad run wrote by hand (#371).
