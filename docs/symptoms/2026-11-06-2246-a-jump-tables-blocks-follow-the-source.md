# A jump table's blocks follow the source

Family: flow

**Symptom:** the right jump table, with the case blocks in another order.

**Try:** Reorder the case labels: the table goes by value and the blocks by source order. Measured on 13.00.9466 with a small
test, at `/O2 /Gy /GX /MT`. Bodies written for cases 3, 1, 4, 2 come out in that order with the table unchanged, against 1,
2, 3, 4 written in order. A body whose code is the tail of another's goes where that one is: case 1's `w();` merged into the
end of `v(); w();`.
