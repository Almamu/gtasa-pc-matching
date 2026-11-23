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

**Where depth can't decide, the declaration line can (fin, #3838).** fin's scan (`~/.cache/gtasa-pc/fm/fin/scan.py`)
went over 1,824 functions with a counter in a for-init or in `for (x =`. It found 86 with a counter-depth mismatch,
about 40 of them false positives (mobile-edited bodies, a wrong overload, or a depth mismatch from another level).
Two rules settle the cases that depth alone can't:

- **A counter declared on a line of its own, ahead of another local of the same block, isn't a for-init.** The
  for-init form would put it after that local. In `CGame::InitialiseWhenRestarting` (53c680) libGTASA declares `i` at
  1367, flat in the else block, before `WaitLoopNumIterations` (1368), with the loop at 1369. That gives `int i;
  const int WaitLoopNumIterations = 50; for (i = 0; ...)` (Game.cpp:856-858). `CPedShelterAttractor::BroadcastDeparture`
  (5ef570) declares its second `i` at 627 ahead of `N` (628), the same way (PedAttractor.cpp:1126-1128).
  `CTaskAllocatorKillThreatsDriveby::AllocateTasks` (69cc30) declares both `i`s one line before their loops (916/917
  and 965/966), so it has `int i; for (i = 0; ...)` twice (taskallocator.cpp:629-630 and 655-656). All three kept
  the bytes.
- **In an r15c splice, how far the block starts below the counter's declaration tells the forms apart.** A for-init
  counter's block starts 2 lines after its declaration: the for's line, then Allman's `{`, then the first statement. A
  counter declared on its own line, flat in an if's body, has its block 3 lines after the declaration. In
  `CWanted::Update` (562c90) `j` is declared on the for's line (254) and its block starts at 256, 2 lines later. So
  the original was `for (uint8 j = i; ...)` (Wanted.cpp:176). Android's `uint8 j;` plus `for (j = i; ...)` declares
  `j` a line above the loop and puts the block 3 lines after it. Same bytes. The row columns don't settle the
  spelling: a re-splice (aud26, #3851) gives ours 24/50/26, Android's 18/44/20 and libGTASA 21/42/22. So neither
  text's loop line is the original's: its init, condition or bound text differs by a few characters (a lead).

fin left one row lead. AllocateTasks' loop condition puts `i++` at column 51, where ours (`i < 8`) gives 23, so the
bound was a 29-character name, not `8`.
