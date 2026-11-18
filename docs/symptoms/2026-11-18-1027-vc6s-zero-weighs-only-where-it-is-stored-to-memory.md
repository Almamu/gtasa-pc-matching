# VC6's zero weighs only where it's stored to memory

Family: registers

**Symptom:** the original keeps the constant 0 in a register over a stretch of compares (`cmp esi, ecx`, `cmp [esi +
18h], ecx`), and ours compares with `test r, r` there. Initialising more locals to 0 there seems a natural way to give
the zero more references.

**Try:** count the zero's references block by block before changing the source. In VC6's colour log (`uses id=1 tv0
refs=N`, with the block's source lines added by a scratch hook at `10707b6e`, the block at `[esp + 30h]`), on
`_TriStripStripTris` (759790, hd37, 2026-11-18):
- a compare against 0 is `refs=0` in every block;
- so is 0 given to a register-candidate local (`bestSize = 0;`, `currentAttempt = 0;`), and zeroing dead locals
  adds nothing at all;
- only a store of 0 to memory counts: an array element or structure field (`binListArray[0].head = NULL`,
  `meshOpFreeLists.edgeFreeList = NULL`), an address-taken local, or a field through a pointer (`->prev = NULL`,
  `->stripLen = 0`). A `volatile` local's `= 0` counts too, but with code.

So a run of compares against 0 gives the zero no weight. Only a memory store of 0 in or around those blocks can keep
it in a register there.
