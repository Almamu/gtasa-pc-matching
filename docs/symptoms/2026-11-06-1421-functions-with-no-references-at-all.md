# Functions with no references at all

Family: game

**Symptom:** small functions in a chunk that nothing in `asm/` calls or points at, in code or in data:
`grep -rn -i 'sub_40EFB0\|40efb0' asm` finds only the function's own file, and the same for the other eight after
`CColLine`'s two (`sub_40EF90` to `sub_40F020`). They look like inline accessors: `lea eax, [ecx + 18h]; ret` twice,
`mov eax, ecx; ret` four times, `(x + 3) & ~3`, a load of `CPools::ms_pColModelPool`, and an `int16` times 1/128.

**Try:** leave them in asm with the reason given, as nothing ties them to a class or a name. Their place after `CColLine`
comes from `functions.csv` putting a nameless function with the one before it, so they may belong to `ColModel.cpp`
next door. `sub_40F000` compiles to the same bytes as Android's `static CColModelPool &GetColModelPool() { return
*ms_pColModelPool; }` in `Pools.h`, but an unreferenced copy of an inline isn't enough to say it's that one.
