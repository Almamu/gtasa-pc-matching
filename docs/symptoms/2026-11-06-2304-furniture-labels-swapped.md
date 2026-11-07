# g_furnitureMan and g_subGroupStore had each other's labels

Family: game

**Symptom:** the bytes match, but `try-func.py` reports `?g_furnitureMan@@3VFurnitureManager_c@@A went to g_subGroupStore`.
The asm had `g_subGroupStore` on `bab380`, 0x2078 bytes, which is the size of `FurnitureManager_c`, and `g_furnitureMan` on
`bad3f8`, 128 subgroups of 28 bytes.

**Try:** swap the two across `asm/`, as is done now. A second label at `407180`,
`_ZN8CGeneral22GetRandomNumberInRangeEii`, confirms `max_0`'s **unconfirmed** suggestion: it satisfies the name check with no other
file changed, so `CGeneral::GetRandomNumberInRange(int32, int32)` agrees with `random`.
