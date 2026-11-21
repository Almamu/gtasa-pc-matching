# A `for`-init counter gets its own block even when the loop is the whole body, and the DWARF dump finds the loops line-diff can't map

Family: loops

**Symptom:** a function whose body is one loop, `for (int i = 0; ...)`, and libGTASA's DWARF lists `i` directly under
the `DW_TAG_subprogram`. With nothing else in the body it looks as if the header declaration and a function-level one
can't differ. Or the loop-scope sweep never flagged a function like that at all.

**Try:** the rule of
[11-20-0711](2026-11-20-0711-r15c-gives-a-for-init-declaration-its-own-lexical-block-so-a-function-level-loop-variable-was-declared-before-the-loop.md)
holds there too: declare the counter before the loop. dmp (#3623) spliced Android's `CPedGroupMembership::Flush`
(PedGroup.cpp) under r15c: `for (int i = 0; ...)` gives `i` a `DW_TAG_lexical_block` of its own, `int i; for (i = 0;
...)` puts it under the subprogram as libGTASA has it, and the code is the same, 122 of 122 bytes. dmp2 (#3625) landed
it:

```cpp
void CPedGroupMembership::Flush()
{
    int i;
    for (i = 0; i < MAX_NUM_MEMBERS; i++)
    {
        if (m_pMembers[i])
            RemoveMember(i);
    }
}
```

lps's scope check (#3561) worked from line-diff's header mapping, so it skipped every loop whose header row didn't map
onto ours. dmp re-ran the scope comparison from the DWARF dump alone (`fm/dmp/kit/scope2.py`) over 10,040 functions: 453
name-scope mismatches, 53 of them a single `for (T x` against a function-scope DWARF variable. It landed 23 functions
(IsPickUpPickedUp, CText::Unload, script10.cpp x4, TaskManager.cpp x3 among them) and dmp2 27 more in held files
(PedGroup.cpp x11, Ropes.cpp x4, five AE functions, roadblocks, Events, Wanted, Vehicle, fluff, PedGeometryAnalyser,
hud), all the same bytes under cl. Where the DWARF lists the counter after another local (ComputePedHitSide's after
iDir, CHud::Shutdown's after hudTxdId), the declaration goes after it.

The block survives even when the loop itself is gone. aud10 (#3634) spliced `ClearAllSuppressedCarModels`, whose
loop r15c folds to a memset: Android's `for (UInt8 loop = 0; ...)` still gives `loop` a lexical block, and `UInt8
loop; for (loop = 0; ...)` puts it at function scope with const 0, as libGTASA has it (24 of 24 bytes both). So a
function-scope counter rules out the header declaration for unrolled, vectorised and memset-folded loops too.
