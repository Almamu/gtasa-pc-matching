# 2026-11-26: doc57, round 5: emission holds, implicit collision constructors, VC6 numbering and colouring, and the readable-local test

**Done.** Docs for the passes after doc56
([its entry](2026-11-26-0328-doc56-round-4b-the-bracket-standard-term-order-inline-lists-line-0-rows-and-definition-order.md)),
from ld4 (sa_modern#4170) to djb (sa_modern#4185). There are eight symptom files, two corrected rows in docs/decompiling.md, and this
entry.

| Pass | PR | Issues | Outcome |
|---|---|---|---|
| ld4 | sa_modern#4170 (merged) | sa_modern#2101 gtasa-windows-matching#1 sa_modern#2735; sa_modern#2739 gtasa-windows-matching#6 unchanged | sa_modern#2101's pad went from 21 locals to 20, the floor. gtasa-windows-matching#1's and sa_modern#2735's statements are now in libGTASA's column shape with the same bytes, and their tags stay. Three colfit reading rules |
| fwd | sa_modern#4171 (merged) | sa_modern#3750 | 84 to 73: libGTASA's definition order in 8 units, and Dress with SetPedState written out. A forward call holds its caller |
| aud72 | none | sa_modern#3750 (audit of sa_modern#4171) | pure reorders, in libGTASA's order. Dress's write-out stands: "callee late, caller early" rules out the call |
| v6m | sa_modern#4172 (merged) | **closes sa_modern#2668**; gtasa-windows-matching#15 sa_modern#2726 unchanged | a block-scoped `dst` per case gives InstWeights' classes with no volatile |
| aud73 | sa_modern#4173 (merged) | sa_modern#2668 (audit of sa_modern#4172) | readable. One comment was wrong: dst+1 is class 1, because the blocks renumber `_res` too |
| hin | none | sa_modern#3750 | bisected the header-inline holds. fwd's names were wrong for 6 of 9. The model: CColSphere and CColPoint without constructors |
| imp | sa_modern#4174 (merged) | sa_modern#3750 | 73 to 71: `~CAEWeaponAudioEntity() {}`, and From ahead of `operator=`. Rules R1 to R9 for implicit and in-class members |
| aud74 | none | sa_modern#3750 (audit of sa_modern#4174) | the destructor is confirmed. From-first is a fit to the score: libGTASA and PC's `??4` copy both put From last |
| cam | sa_modern#4175 (merged) | sa_modern#3750 | Camera.cpp 14 to 5 by libGTASA's order, with 13 guards renamed in config/data. Statics' order is emission order |
| aud75 | none | sa_modern#3750 (audit of sa_modern#4175) | pure reorder, DWARF order and guards verified. ccs's change doesn't break Camera |
| cen | sa_modern#4176 (merged) | sa_modern#3750 | census of the 62 then left, by unit and cause ([entry](2026-11-26-0810-cen-census-of-the-62.md)) |
| rad | sa_modern#4177 (merged) | sa_modern#3750 | nullsub_343 is `CRadar::SetRadarMarkerState`. Radar.cpp 4 to 2, total 62 to 60 ([entry](2026-11-26-0733-rad-nullsub-343-is-cradar-setradarmarkerstate-radar-4-to-2.md)) |
| b2s | sa_modern#4178 (merged) | **closes sa_modern#2799** | Blend2Weights in natural term order through one `inNormal` local, with no volatile. VC6 numbers locals by first use |
| aud76 | none | sa_modern#2799 (audit of sa_modern#4178) | `inNormal` is readable, and the 54 bracket pairs are honest (one is inert) |
| v6n | none | gtasa-windows-matching#15 sa_modern#2291 unchanged | the x87 home is a stack-slot decision. Scheduler node costs of locals: readable forms peak at 190 of 199 |
| ccs | sa_modern#4179 (merged) | sa_modern#3750 | 60 to 47: CColSphere and CColPoint without constructors, libGTASA orders, and Placeable.h's two DWARF-only declarations as the payment |
| gml | sa_modern#4180 (merged) | sa_modern#3750 | comment only: From's comment states the evidence. libGTASA's gamelogic order holds 4 of the 5 |
| cm2 | sa_modern#4181 (merged) | sa_modern#3750 | 47 to 42: Camera.cpp 5 to 0. ConeCast is held by the implicit CColSphere chain |
| iss | sa_modern#4182 (merged) | all open issues | issue and board review ([entry](2026-11-26-0915-iss-issue-and-board-review.md)) |
| v6d | sa_modern#4183 (merged) | sa_modern#3039 (one of two sites); gtasa-windows-matching#11 unchanged | the skip path's labels are gone, through a named copy `h`. Colour priorities |
| aud79 | none | sa_modern#3039 (audit of sa_modern#4183) | `h` is a readable named copy. The DXT1 scan's tag is accurate |
| aud77 | sa_modern#4184 (merged) | sa_modern#3750 (audit of sa_modern#4179) | the constructors are confirmed (symbols and guards identical). PedGeometryAnalyser is in libGTASA's order, still 0 of 40. script5 stays a fit |
| aud78 | none | sa_modern#3750 (audit of sa_modern#4181) | pure reorder, guards right. ColDet's place is its pass-mates', not a new rule |
| sum4 | none | gtasa-windows-matching#16 | round 4's status and six questions ([comment](https://github.com/Almamu/gtasa-pc-matching/issues/3296#issuecomment-7182026297)) |
| djb | sa_modern#4185 (open) | sa_modern#3403 | PC tested `LaRiotsActiveHere()` plainly: `== true` is 3 bytes off, and libGTASA can't tell them apart. Comment-only (RV). sa_modern#3403 has nothing unticked once it merges |
| ups | sa_modern#4186 (open) | sa_modern#3750 | UpdateSkip is held by GetHeading's precompiled ATan2 when Placeable.h is parsed first. gamelogic is in libGTASA's order with From last, and the total stays at 42 |

Counts (`link7.py --compare`, of 11735):

- sa_modern#3750 went from 89 to 42 since round 4 began. In this round it went from 84 (after sa_modern#4168) to 73 (sa_modern#4171), 71
  (sa_modern#4174), 62 (sa_modern#4175), 60 (sa_modern#4177), 47 (sa_modern#4179) and 42 (sa_modern#4181), in 30 objects.
- Issues closed: sa_modern#2668 (sa_modern#4172) and sa_modern#2799 (sa_modern#4178).
- Open issues: 31 (gh, 09:57Z). The maintainer reopened gtasa-windows-matching#9 at 09:16Z, after iss counted 30.

**Learned.** There is one file per finding in docs/symptoms, all from 2026-11-26-1001:

- [*cl 13's holds*](../symptoms/2026-11-26-1001-cl-13s-holds-forward-calls-hold-callers-an-implicit-member-holds-its-first-user-once-per-constructor-link-and-pass-mates-come-out-in-definition-order.md)
  (ol0, fwd, aud72, imp's R1 to R9, ccs, cm2, aud78). Functions that need nothing come first, then the late
  inline batch, then the waiting functions. A forward call holds its caller. An implicit member holds its first user,
  and an earlier inline body counts as a user. A constructor chain waits once per link. "Callee late, caller early"
  rules out inlining. Pass-mates come out in definition order.
- [*Inline copies and static guards are evidence*](../symptoms/2026-11-26-1001-the-originals-inline-copies-and-function-static-guards-show-its-emission-passes-where-link7-scores-neither.md)
  (aud74, gml, ups, cam). link7 scores neither.
- [*CColSphere and CColPoint declare no constructor*](../symptoms/2026-11-26-1001-ccolsphere-and-ccolpoint-declare-no-constructor-the-implicit-ones-give-the-same-bytes-and-guards-and-the-originals-emission-order.md)
  (hin, ccs, cm2, aud77, aud78).
- [*VC6 numbering*](../symptoms/2026-11-26-1001-vc6-numbers-locals-by-first-use-ranks-an-early-offset-read-by-its-symbols-index-and-renumbers-unevenly-across-block-scoped-declarations.md)
  (v6m, aud73, b2s). Locals are numbered by first use. The early rank is 0x20·index + 2·offset + 0x27.
  Block-scoped declarations renumber address temporaries and `_res` unevenly.
- [*VC6 colouring, x87 home and scheduler costs*](../symptoms/2026-11-26-1001-vc6-a-named-copy-of-a-value-changed-in-place-moves-colour-priorities-the-x87-home-is-a-stack-slot-decision-and-locals-have-scheduler-node-costs.md)
  (v6d, v6n).
- [*The readable-local test*](../symptoms/2026-11-26-1001-a-local-that-steers-the-compiler-is-readable-when-it-is-used-names-something-real-and-carries-every-relevant-use.md)
  (aud73, aud76, aud79). The local is used, names something real, and carries every relevant use.
- [*Score fits must say so*](../symptoms/2026-11-26-1001-a-definition-order-that-fits-link7s-score-against-libgtasa-and-pcs-own-copy-evidence-must-say-so-in-its-comment.md)
  (aud74, aud77).
- [*colfit hints*](../symptoms/2026-11-26-1001-colfits-macro-hint-on-an-assignment-is-a-compound-assignment-a-qualified-callees-row-sits-at-its-start-and-constant-operands-leave-no-row.md)
  (ld4, djb).

**Decided.**

- docs/decompiling.md's two rows that prescribed `CColPoint() {}` (the static CColPoint array's vector constructor
  iterator) and `CColSphere() {}` (ProcessColModels' guard bits) are corrected in place, citing sa_modern#4179. Both dated from
  before `CVector() {}`. The implicit constructors give the same symbols and guards, and the declared ones give the
  wrong emission order. aud69's rule
  ([11-26-0320](../symptoms/2026-11-26-0320-check-that-a-pr-claiming-a-decompiling-md-correction-actually-changed-decompiling-md.md))
  asks for the edit itself, not only a symptom file.
- Nothing was tagged or untagged here.

**Next.**

- ups (sa_modern#4186) and djb (sa_modern#4185) are open. Once sa_modern#4185 merges, sa_modern#3403 has nothing unticked, and closing it is the
  maintainer's call. sts (StencilShadows: both TransformIntoWorldSpace overloads after CPlaceable, at libGTASA's
  Placeable.h:255 and :266) has claimed the work and has no result yet.
- gtasa-windows-matching#16's open questions from sum4: 2 (does D3D9CUBEFORMATSET, an invented `#define`, count as an invented helper),
  3 (sa_modern#2167's single `static __inline` clearer), 5 (gtasa-windows-matching#17's `.rdata`-motivated NO_PCH_UNITS entry) and 6 (proved-blocked
  issues: keep them open as debt or close them). Question 1 is moot (sa_modern#4178 closed sa_modern#2799), and 4 is done (sa_modern#4177).
- gtasa-windows-matching#9: the maintainer reopened it at 09:16Z, which answers part of question 6. Its three tags are still at
  replay.cpp:2119, 2349 and 2369, and zsrv's c2b2 claimed it at 10:06Z.
- sa_modern#3750's 42, by cen's census (sa_modern#4176) and what landed since:
  - the 26 or so functions held in the original that nothing explains (pathfind, text, WaterLevel, Range, glass and
    others);
  - replay's implicit `CPlayerInfo::operator=` chain (no libGTASA CU);
  - Wanted's template member (R7);
  - the four `.pch` waiters, whose `.bss` proves `/Yu`;
  - StencilShadows (sts);
  - TaskGoTo's ComputeDetourTarget;
  - AECollisionAudioEntity's ReportWaterSplash;
  - Radar's CalculateCachedSinCos, which uses GetHeading like UpdateSkip, so ups's mechanism may apply.

  fwd and hin leads: the 11 units where libGTASA's whole order is worse (PC differs there), and hin's rule to bisect
  a held body before naming the inline.
- script5's ClearSpaceForMissionEntity is a score fit (aud77) with no comment saying so. That needs a comment-only
  touch-up, as sa_modern#4180 did for From.
- Comment nits from the audits: aud78 on Camera.cpp's ordering note (the 32 DW symbols move Birdy only), aud76's
  inert `(matrix1->_23)`, and aud75's "-32..+2" (cwprobe gives -31..+2).
