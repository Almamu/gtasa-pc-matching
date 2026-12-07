# 2026-11-27: doc62, round 9's landings: two issues closed, an empty inline's copy, epilogue returns, an inline's return shape and the data moves

**Done.** Docs for round 9's landings and their audits after doc61
([its entry](2026-11-27-0501-doc61-rounds-8b-9-proofs-the-fakematch-mechanisms-compile-order-inlining-and-wanteds-run.md)),
which left k16, dat, tgc, rd3, aud96 and sum6 for this pass. There are six symptom files and this entry, and three
earlier files got update notes. Every PR below is merged with the same bytes (build.py `matches`, 23343eaae1b8ec10).

| PR | pass | what | audit |
|-|-|-|-|
| sa_modern#4221 | k16 | gtasa-windows-matching#18's seven stand-ins' content from libGTASA's DWARF locals; Debug.h's DebugLine3D as an empty inline, five `if (0)`s gone, tags kept | aud96: **fails**. The inline's COMDAT moved LINK's `.text` (89.82% to 19.75% in place); fixed by sa_modern#4228 |
| sa_modern#4222 | tgc | 17 tag comments in 14 files state the current mechanism, comment-only | aud97: 13 right, 4 fixed by sa_modern#4225 |
| sa_modern#4223 | doc61 | rounds 8b and 9 docs; found sa_modern#4221's regression | docs |
| sa_modern#4224 | dat | sa_modern#2746: CDecisionMakerTypes, occlusion.cpp's vertexbufferT and GUID_NULL from source, no `.bss` left in asm/ | aud98: passes; GUID_NULL asked on sa_modern#2746 (7210839183) |
| sa_modern#4225 | aud97 | four sa_modern#4222 comments corrected (gtasa-windows-matching#3, gtasa-windows-matching#13, gtasa-windows-matching#10, gtasa-windows-matching#11), comment-only | (the audit's fix) |
| sa_modern#4226 | rd3 | **closes sa_modern#2739**: CRope::Update with no probe, through DoControlsApply's crane-test local; sa_modern#4067's four locals reverted | aud100: passes, readable but against libGTASA's text; flags on sa_modern#2739 (7210954473) |
| sa_modern#4227 | dx2 | **closes sa_modern#3039**: the plain DXT1 scan, a `return raster;` in each final arm | aud99: passes (sa_modern#3039 7211046796) |
| sa_modern#4228 | aud96 | DebugLine3D back to declarations, the five `if (0)`s back, CheckGrid's count fits libGTASA's DWARF; tags kept | (the audit's fix; its own gates) |

**Counts** (on main e7ada0d62, `link7.py --compare`, 06:00Z): sa_modern#3750 at **21** of 11736 functions out of place, in 14
of 473 objects, as at doc61's entry. LINK 7's `.text` bytes in place **89.82%** (0x3be61e of 0x42afd9) again, with 716
of 883 objects at the original's address and 74 of the SecuROM pass's 204 functions off theirs. `.rdata` bytes in place
**89.57%**, 310 of 332 objects laid out as the original's (sa_modern#4224's two asm objects are gone from the totals), `.data`
100%. Issues: sa_modern#2739 and sa_modern#3039 closed, **26 open** (gh, 06:01Z), 18 of them FAKEMATCH issues; `git grep 'FAKEMATCH
(#' -- src` gives 30 lines across those 18. build.py `matches` on e7ada0d62, before and after the docs.

**Learned.** One file per finding in docs/symptoms, all from 2026-11-27-0612:

- [*A called empty inline is never byte-neutral*](../symptoms/2026-11-27-0612-a-called-empty-inline-is-never-byte-neutral-in-cl-13-as-it-leaves-a-copy-the-original-may-lack-so-gate-inline-changes-on-link7s-text-bytes-and-objects-at-address.md)
  (k16, aud96): the COMDAT copy, why the order and COMDAT counts missed it, why libGTASA's weak DebugLog (variadic)
  isn't evidence, and the gate for inline changes. 11-26-1438's bytes-in-place file has an update note.
- [*VC6's epilogue copies*](../symptoms/2026-11-27-0612-vc6-copies-the-epilogue-into-each-final-arm-so-returning-a-pointer-in-every-arm-adds-a-colouring-use-per-block-with-the-same-code.md)
  (dx2, aud99), with dx2's lever table. dxt's block-weight file has an update note: it's that rule's second kind.
- [*An inline's return shape and its caller's numbering*](../symptoms/2026-11-27-0612-cl-13-an-inlined-functions-return-shape-changes-its-callers-numbering-as-if-return-true-return-false-gives-each-copy-a-return-local-and-one-return-a-c2-temporary.md)
  (rd3, aud100), with the `? true : false` constraint. doc61's CRope file has an update note.
- [*The data moves*](../symptoms/2026-11-27-0612-asm-data-left-after-a-class-k-change-can-move-without-a-header-change-an-unread-array-leaves-its-sections-alignment-to-the-previous-row-and-guid-null-is-written-by-hand.md)
  (dat, aud98), and `/Yu`'s `.data` definition order.
- [*Tag comments as claims*](../symptoms/2026-11-27-0612-a-fakematch-comment-is-a-claim-about-the-mechanism-so-rewrite-it-when-the-model-changes-and-audit-the-rewrite-like-code.md)
  (tgc, aud97).
- [*The deps/wine z: drive*](../symptoms/2026-11-27-0612-find-l-or-grep-r-on-deps-follows-wines-z-drive-to-the-whole-filesystem-so-search-each-sdk-directly-and-never-deps-wine.md)
  (dat's warning), as a tools note.

**Decided.**

- The gate for header and inline changes is now link7's `.text` bytes in place and objects at the original's address,
  beside the order count (aud96). doc61's first Next item is done: the original has no DebugLine3D copy anywhere, so
  the overloads stay declarations.
- sa_modern#2739's and sa_modern#3039's forms are landed as readable with no tag. sa_modern#2739's goes against libGTASA's text (the if form, no
  local), stated in its comment and on the issue.
- No tag was added or removed by this entry.

**The seven questions sum6 asked on gtasa-windows-matching#16** ([7210194773](https://github.com/Almamu/gtasa-pc-matching/issues/3296#issuecomment-7210194773),
04:54Z). None has an answer: the maintainer's last comment is from 2026-11-26 10:29Z (checked 06:01Z). The merges of
sa_modern#4221 to sa_modern#4228 aren't rulings.

| # | question | status |
|-|-|-|
| 1 | gtasa-windows-matching#18: (a) accept sa_modern#4221's empty-inline DebugLine3D; (b) does class K cover dead blocks whose locals libGTASA's DWARF keeps (TxdLoad, Shadows, CheckGrid)? | (a) is moot: aud96 showed the exe contradicts the empty inline, and sa_modern#4228 reverted it. (b) open |
| 2 | sa_modern#4199: accept main's `.cpp` inline of RequestTxd and close it? | open |
| 3 | gtasa-windows-matching#17: a tools-side per-unit PCH setting for script9? | open |
| 4 | text.cpp's four byte-identical functions renamed in config (link7 21 to 19)? | open |
| 5 | 486840: DrawDebugCube or DrawDebugSquare? | open |
| 6 | aud86's caveat on sa_modern#4202: should the removal rule skip members whose line spacing shows a body? | open |
| 7 | Wanted: accept wnt's fitted order (21 to 20) or keep it? | open |

Two newer ones: GUID_NULL's hand-written definition (sa_modern#2746, aud98) and aud100's flags on sa_modern#2739's `? true : false`.

**Next.**

- Comment touch-ups (cm8, running): DoControlsApply's comment to say libGTASA's text is the if form with no local
  (aud100), and d3d9dxttex.c's "merges the six returns back into one epilogue" to say VC6 copies the epilogue into each
  arm either way (aud99).
- mvt (sa_modern#2746, the movie tool's tables), irs and epm are still running; their results are for the next pass.
- The return-shape lever on the other C2 numbering tags (gtasa-windows-matching#1, gtasa-windows-matching#7, gtasa-windows-matching#6, gtasa-windows-matching#8, gtasa-windows-matching#9, gtasa-windows-matching#12, gtasa-windows-matching#14): list the
  inlines whose bodies are the unit's own and are expanded ahead of each site. Not tried yet.
- The epilogue lever on VC6's other colouring and register cases: count the exe's epilogue copies first.
- The maintainer's answers to the seven questions and the two newer ones; question 1(b) decides gtasa-windows-matching#18's seven tags.
