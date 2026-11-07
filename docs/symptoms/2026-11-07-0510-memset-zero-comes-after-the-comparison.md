# A small memset's zero isn't shared with the comparison before it

Family: data

**Symptom:** `test ecx, ecx; jle` and then `xor edx, edx` with three register stores inside the `if`, where your three `= NULL`
stores give `xor edx, edx; cmp ecx, edx; jle`, with the zero made before the test and used for both.
Seen in `CCustomBuildingDNPipeline::pluginExtraVertColourConstructorCB` (`5d6d10`, #222).

**Try:** `memset(p, 0, sizeof(struct))`. cl's intrinsic expands to the same `xor` and stores, with its zero made too late to
be shared with the comparison. Stores through `uint8 **` or `uint32 *` both kept the shared zero.
