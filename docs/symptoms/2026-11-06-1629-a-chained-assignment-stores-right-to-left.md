# A chained assignment stores right to left

Family: order

**Symptom:** two stores of the same value are swapped: the game writes `[esi+4]` then `[esi+8]`, and `cl` writes `[esi+8]`
then `[esi+4]`, from Android's `cluster->data = cluster->currentData = data;` in `RxClusterSetData` and
`RxClusterSetExternalData`. `cl` stores the innermost assignment first.

**Try:** two statements, in the order the asm stores them: `cluster->data = data; cluster->currentData = data;`. It did
the same for `numAlloced = numUsed = numElements`, and matched `RxClusterSetData`, `RxClusterSetExternalData` and
`RxClusterResizeData` (#371).
