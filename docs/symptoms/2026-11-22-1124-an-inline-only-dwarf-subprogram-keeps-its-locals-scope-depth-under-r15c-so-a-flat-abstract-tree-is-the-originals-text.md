# An inline-only DWARF subprogram keeps its locals' scope depth under r15c, so a flat abstract tree is the original's text

Family: locals

**Symptom:** a local that ours and Android's text declare inside an `if` block is at function scope in libGTASA's
abstract (inline-only, `DW_INL_inlined`) subprogram, and the difference gets put down to the abstract DIE rather than
the source. dwl (#3788, its PR body's "Triaged, not changed") read `particleProduceFootSplash` that way: libGTASA's
abstract DIE (0x00cff875, Ped.cpp:4514) has `SPLASH_RADIUS` (4531), `fxMults` (4534) and `vec` (4521) directly under
the subprogram, then `i` (4536) in a block and `pos`/`zeroVec`/`speed` one block deeper. Ours (Ped.cpp:2115-2141) and
Android's (Ped.cpp:2349-2374) put the first three inside `if (ThePed->GetIsOnScreen()) { ... }`.

**Try:** take the abstract tree's depth as the source's. Compiled with r15c (`~/.cache/gtasa-pc/fm/vdep/acc.sh` on
Android's Ped.cpp), Android's text gives an abstract DIE with that `if` block: `SPLASH_RADIUS`, `fxMults` and `vec` in a
`DW_TAG_lexical_block` under the subprogram, `i` and the loop's locals one and two levels below it. So the abstract
DIE drops no level here, and libGTASA's flat top level is a body with no block round those three, such as an early
`if (!ThePed->GetIsOnScreen()) return;`. Whether PC's 5e3630 takes that form is a lead for a source pass (try-func
on Ped.cpp); this note only corrects the triage. Of the 109 inline functions with abstract DIEs in more than one
libGTASA unit, 8 have trees that differ between units, and each of those is another source file's copy (other lines,
same depths), so nothing there shows a level lost either. Constructors and destructors are the exception that does hold
([11-22-1124](2026-11-22-1124-clang-puts-a-constructors-or-destructors-body-in-a-lexical-block-of-its-own-so-a-local-in-that-block-was-declared-at-function-scope.md)).
