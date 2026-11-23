# A const_value 0 on a flag assigned a call's result is clang dropping the range, and a 0-then-1 list is a literal `= true` store

Family: locals

**Symptom:** libGTASA's DWARF gives a loop flag a location list that is constant 0 and then constant 1. Android's text
assigns the flag a call's result, and under r15c that text gives the flag a single `DW_AT_const_value 0`.
[11-15-1519](2026-11-15-1519-what-libgtasas-location-lists-settle-and-what-they-dont.md) reads a single const_value
as "never set". `FxManager_c::FreeUpParticle` (4a9400) is the case: its `done` is DIE 944, and Android has
`if (!pFxSys->m_mustCreatePrts) done = pFxSys->m_bpPtr->FreePrtFromSystem(pFxSys);`.

**Try:** store the literal: `if (Call()) done = true;`. libGTASA's `done` is 0 over [+0x4,+0x10) and 1 over
[+0x10,+0x3e). rck (#3935) spliced Android's fxManager.cpp with r15c. Android's assignment gives `const_value 0`.
Four other forms give libGTASA's list exactly: `if (FreePrtFromSystem(pFxSys)) done = true;` with or without braces,
with `== true`, and with the call folded into the `m_mustCreatePrts` test by `&&`. So the original stored a literal
true. A const_value 0 on Android's form isn't a flag that was never set: clang dropped the range of a value that
wasn't constant. Read a const_value on a local the text assigns from a call that way, and splice before believing
it. A 0-then-1 list places the stores
([11-20-0306](2026-11-20-0306-a-constant-range-that-starts-after-the-declarations-with-a-line-0-row-is-a-statement-not-initialisers.md)),
but it can't tell the four spellings apart. cl 13 gives `bool8 done = false; while (!done) { ...; if
(!pFxSys->m_mustCreatePrts) { if (pFxSys->m_bpPtr->FreePrtFromSystem(pFxSys)) { done = true; } } }` the same bytes.
rck landed that and removed the #3818 tag (fxManager.cpp:344-366). Android's own form is 44 bytes off
([11-22-1543](2026-11-22-1543-a-located-dwarf-local-holding-a-call-result-our-text-indexes-with-directly-is-a-named-copy-pc-folded.md)'s
flag-loop bullet). Before that, decompiling.md's `FreeUpParticle` row matched a do-while (#81).

`vloc.py OBJ MANGLED [names]` (`~/.cache/gtasa-pc/fm/rck/kit/`) prints each local's ranges as offsets from the
function's start, for libGTASA or for a spliced object, so the two lists can be compared line by line. rck left
two leads here. The test's rows are 953:7 and 953:15, and rck asked whether an `if(` spelling explains the second. libGTASA
also has one more line ahead of that test than ours.
