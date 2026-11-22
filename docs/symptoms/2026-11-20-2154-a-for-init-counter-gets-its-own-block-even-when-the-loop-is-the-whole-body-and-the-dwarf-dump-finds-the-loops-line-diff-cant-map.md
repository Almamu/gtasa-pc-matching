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

**A flat counter isn't an LLVM artefact (abs, #3827).** dwl's PR body (#3788) said most for-init counters that
libGTASA has at function scope are "LLVM artefacts", for three reasons: a constructor's body is a block, a fully
unrolled or folded loop loses its block, and abstract DIEs drop levels. It left about 20 of them. The folded-loop
reason is aud10's case above, which keeps its block, and the abstract-DIE reason doesn't hold either
([11-22-1124](2026-11-22-1124-an-inline-only-dwarf-subprogram-keeps-its-locals-scope-depth-under-r15c-so-a-flat-abstract-tree-is-the-originals-text.md)).
abs spliced
`CMessages::ClearPreviousBriefArray` (69de70) with r15c. libGTASA has `C` (643) directly under the subprogram (641),
and its `<` row is 645:16. The splice of `Int16 C; for (C = 0; C < 20; ...)` reproduces both exactly, so in a concrete
function the flat counter is the original's text. That one stayed as it is (messages.cpp:437), because mobile added an
`if (!SkipBriefsClear)` to the body. The constructors are the exception: clang already gives a constructor's body a
block of its own
([11-22-1124](2026-11-22-1124-clang-puts-a-constructors-or-destructors-body-in-a-lexical-block-of-its-own-so-a-local-in-that-block-was-declared-at-function-scope.md)).
In the `CQuadTreeNode` constructor's splice, `int32 i; for (i = 0; ...)` and the for-init form both put `i` at depth 1,
so the depth can't choose there. Only the declaration's line and the header's columns can. abs's leads, listed in
`~/.cache/gtasa-pc/fm/abs-result.txt`, are about 20 for-init counters. Each non-constructor needs splicing:
CPtrNodeSingleLink::Remove, ~CVehicleStructure's i/pFrame, and the header inlines of CAcquaintance, CDecisionMaker,
CPointRoute, CPatrolRoute, CEffectUserList and CEscalator. Nobody has spliced an unrolled loop's flat counter for this
check, so measure it too. fin (#3838) applied the rule to four functions with the same bytes, among them
CGame::InitialiseWhenRestarting and CWanted::Update, the second the other way round (`for (uint8 j = i; ...)` from the
declaration on the for's line). It left the unrolled loops and the header inlines as leads (its PR body lists them).
