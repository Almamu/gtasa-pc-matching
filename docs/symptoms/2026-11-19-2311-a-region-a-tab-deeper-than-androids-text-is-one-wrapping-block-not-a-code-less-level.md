# A region a tab deeper than Android's text is one wrapping block, not a code-less level

Family: flow

**Symptom:** libGTASA's rows put a body one tab deeper than Android's text, with no code for the extra level, and it
reads as a code-less statement round that body. #3445 untagged #2820's teargas `if (1)` in `CProjectileInfo::Update`
(738b20) that way: 847:10, 849:11 and 850:8 are each a tab deeper than Android's text.

**Try:** map the depth over the whole function before reading one body's tab (v2820, #3453). There the extra tab is
region-wide: every row after the active test (778) to the loop's end is one deeper than Android's text, and the rocket
arm (854, then 857:18, 862:27) has the same shape with no lines for an opener. The level belongs to the active test,
which wraps the loop body where Android has `if (!...) continue;`; 778:7 and 778:18 put the member 11 columns after
the condition's start, with no column for a `!`:

```cpp
        if (pProjInfo->m_bProjectileActive)
        {
            if (pProj->m_nPhysicalFlags.bIsInWater)
                pProjInfo->RemoveFXSystem(false);
```

Same bytes. Pin each test's spelling against a sibling statement's depth before counting a tab: this file mixes `if(`
and `if (` (963:10 is `if(` among depth-6 statements at 956/958/961; 849:11 is `if (` above a depth-7 call), and the
teargas type test 839:8 is `if(` at vecTestPos's depth (819:56) with its body one tab below it. So no level is left
for `if (1)`; it stays tagged, as cl needs it (without it, or with only the wrapping block, the function is 3 bytes
longer, 0xd43 against 0xd40).

The DWARF can't settle a code-less level: LLVM drops a lexical block that holds only another block. It can settle a
block with locals: vdep (#3457) took a region as a real block only where libGTASA declares the region's locals in a
lexical block. `BreakObject_c::Init`'s pAtomic to objPos are in one, and Android's early return compiled with r15c gives
8 scope differences against none for the `if (... == rpATOMIC) { ... }` form; `CPopulation::PlaceCouple`'s fRadius,
bFoundGround, fGroundZ, z, pManPed and pWomanPed are at function level, so #3417's `if (couple) { ... }` (6 scope
differences) went back to #2958's early return, same cl bytes. The block added ahead of the statics renamed them
(`?HD@` to `?HE@`), as in [11-16-2352](2026-11-16-2352-a-new-block-renumbers-a-functions-static-locals-and-only-the-full-link-sees-it.md).
