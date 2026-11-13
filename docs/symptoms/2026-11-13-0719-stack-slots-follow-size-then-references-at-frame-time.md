# Stack slots follow size, then references counted before cross-jumping

Family: locals

**Symptom:** the code is the original's but two locals or temporaries sit in each other's stack slots, or the frame is a
slot bigger, and no declaration order, scope or name moves them (CreateInstance 4c9680, TestSphereAgainstSectorList
566140, sub_5f8900, GeneratePedCreationCoors 44e790 and three more in #2153's list).

**Try:** run the logging compiler and read the function's `frame` lines ([The frame](../decompiling.md#the-frame)).
cl 13 takes the memory variables smallest first and, of one size, most referenced first (a tie to the one that got its
count first), puts each in the last slot made that it fits and isn't live with, gives slot 0 the lowest address, and
above 128 bytes sorts the slots by references per byte with an unstable quicksort. References are counted before
cross-jumping, so a store or destructor call that's later merged away still counts: that's the lever. TestSphereAgainstSectorList
matches with its two `return pEntity` blocks as one `if (NumCols || ...)` (one `~CMatrix` copy fewer, so OurMat's
density drops to OurColData's); sub_5f8900 gets every slot right with `if (Count() == 1 && a && b) bForceFront = true;`
instead of `bForceFront = a && b;` (whose false store is merged later); CreateInstance's slots come right with
Android's if/else, which stores pParentFrame once more. When two variables tie on references, the slot order follows
which is loaded first, so a swapped pair of spilled pointers can be an operand-order problem (44e790). Replay a log with
other counts with `/home/owner/.cache/gtasa-pc/helpers/lgslot/framesim.py`.
