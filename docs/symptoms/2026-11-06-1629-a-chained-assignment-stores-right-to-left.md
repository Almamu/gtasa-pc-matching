# A chained assignment stores right to left

Family: order

**Symptom:** two stores of the same value are swapped: the game writes `[esi+4]` then `[esi+8]`, and `cl` writes `[esi+8]`
then `[esi+4]`, from Android's `cluster->data = cluster->currentData = data;` in `RxClusterSetData` and
`RxClusterSetExternalData`. `cl` stores the innermost assignment first.

**Try:** two statements, in the order the asm stores them: `cluster->data = data; cluster->currentData = data;`. It did
the same for `numAlloced = numUsed = numElements`, and matched `RxClusterSetData`, `RxClusterSetExternalData` and
`RxClusterResizeData` (#371).

It decides stack slots too: `MinX = MinY = MinZ = 10000.0f; MaxX = MaxY = MaxZ = -10000.0f;` stored and placed the six bounds
differently from `CWaterCannon::PushPeds` (7295e0, #313), which stores them as `MinX, MaxX, MinY, MaxY, MinZ, MaxZ` and
matched with one initialiser each, in that order.
