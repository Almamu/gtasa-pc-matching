# 2026-11-26: doc59, round 7: payments both ways, the offset gap, per-key shifts, the census floor and Magnitude's hold

**Done.** Docs for the passes after doc58
([its entry](2026-11-26-1444-doc58-round-6-copy-order-as-include-and-pch-evidence-vtable-emission-count-blocked-bodies-and-cl-13-against-vc6s-levers.md)),
from mbo (sa_modern#4201) to ibp (sa_modern#4207). There are eight symptom files and this entry, and two earlier files were corrected in
place. aec (AECollisionAudioEntity's PlayBulletHitCollisionSound) is still running, and its findings are left for the
next pass.

| PR | Pass | Issues | Outcome | Audit |
|---|---|---|---|---|
| sa_modern#4201 (merged) | mbo | sa_modern#3750, sa_modern#4199 (new) | Physical.h's and PedIntelligence.h's in-class accessors in the order of the original's copies: own plus copies 1142 to 1138, link7 42. RequestTxd tagged FAKEMATCH (sa_modern#4199), comment only | none |
| sa_modern#4202 (merged) | pay | **closes sa_modern#4195** | the nine sa_modern#4195 bodies back in their headers, each header paid by removing declarations PC doesn't have: own plus copies 1138 to 1131, link7 42, rooms one symbol wider downward | aud86: PASS. The rule exists and has precedent. Caveat: the original's headers probably had the 17 members as unused inlines. Lead: GetPedDecisionMakerTypeInGroup's place (no PR) |
| sa_modern#4203 (merged) | cen2 | sa_modern#3750 | TaskGoTo, TaskCar and Population in libGTASA's definition order: 42 to 39, and the census of the 39 ([journal](2026-11-26-1534-cen2-census-of-the-42.md)) | aud87: sound. Pure reorders, and the census matches link7. Nits on the journal's wording and mates.py's five-digit lines (no PR) |
| sa_modern#4204 (merged) | gpd | sa_modern#3750 | GetPedDecisionMakerTypeInGroup's body ahead of GetMentalState, copy at 5feca0: PedIntelligence 25 to 24. IsBopping/StopBopping found count-blocked | aud88: sound |
| sa_modern#4205 (merged) | rdr | sa_modern#3750 | Radar.cpp's Pad.h ahead of Camera.h, and InitFrontEndMap between Shutdown and AddBlipToLegendList: 39 to 37, `.text` 86.47% to 86.68% | aud88: sound, except the comment's "first header with inline bodies" mechanism, fixed in sa_modern#4206 |
| sa_modern#4206 (merged) | aud88 | sa_modern#3750 | Radar.cpp's comment states the hold as the IL offset gap, comment only | (is the audit) |
| sa_modern#4207 (merged) | ibp | sa_modern#3750 | IsBopping's body in TaskCar.cpp (libGTASA's :6859), copy at 63c8e0: TaskCar 11 to 10. StopBopping count-blocked, commented in its class | none yet |

Passes with no PR: aud86 (sa_modern#4202's audit), aud87 (sa_modern#4203's audit), pcw (the `.pch`-wait units by the offset gap: no
lever), tcp (no backed payment in TaskCar.h, and the per-key correction to gpd; its IsBopping lead became sa_modern#4207) and
mag (Magnitude's hold, and AECollision's libGTASA order). aec is still running.

Counts (`link7.py --compare`, main 48dac549d):

- sa_modern#3750: **37** of 11736 out of place, in 26 of 473 objects. That is down from 42 at the start of cen2's census
  (be476a50f) and from 89 when round 4 began.
- LINK 7's bytes in place: `.text` 86.68%, `.rdata` 87.99%. `.rdata` objects laid out as the original's: 309 of 333.
  `.data` 215/216 and `.bss` 241/241 didn't change.
- Every gate log of the round has build.py `matches` with sha 23343eaae1b8ec10.
- Issues: sa_modern#4195 was closed by sa_modern#4202 (15:55Z). sa_modern#4199 (RequestTxd's body in streaming.cpp) was opened by mbo (14:44Z).
  There are 30 open issues (gh, 18:07Z), down from 31 at doc58's entry.

**Round 4's questions.** All six are answered (gtasa-windows-matching#16, the maintainer's ruling of 10:18Z):

| Q | Answer | Where |
|-|-|-|
| Q1 | moot: sa_modern#4178 closed sa_modern#2799 | [rulings](../symptoms/2026-11-26-1438-the-maintainers-rulings-of-2026-11-26-fakematch-issues-close-only-when-no-tag-is-left-2167s-statics-are-readable-and-script9-was-built-with-the-pch.md) |
| Q2 | D3D9CUBEFORMATSET (sa_modern#4167) and skind3d9generic.c's D3D9SKIN* blend macros (sa_modern#2762) are readable, untagged | same |
| Q3 | sa_modern#2167's cache-clearing statics are readable (sa_modern#4188) | same |
| Q4 | done: sa_modern#4177's SetRadarMarkerState | same |
| Q5 | script9.cpp was built with the precompiled header: as a no-PCH unit its constants and three functions come out wrong | same |
| Q6 | a FAKEMATCH issue closes only when no tag is left (gtasa-windows-matching#9 reopened) | same |

**Learned.** One file per finding in docs/symptoms, all from 2026-11-26-1812:

- [*The offset gap, not the first header*](../symptoms/2026-11-26-1812-a-header-inline-waits-on-a-precompiled-one-by-the-units-il-offset-gap-not-because-its-header-is-the-first-with-bodies-so-measure-the-gap-before-moving-an-include.md)
  (aud88, pcw, rdr). Radar.cpp parses bodies ahead of Placeable.h, and its inlines were held anyway. pcw's waits.py
  measures each gap: 2057 to 19458 bytes in the four `.pch`-wait units, against include moves worth a few hundred.
  The [include-order file](../symptoms/2026-11-26-1438-a-units-header-inline-copies-inside-its-own-run-give-the-originals-include-order-and-androids-include-lists-dont.md)
  and [the copies-and-guards file](../symptoms/2026-11-26-1001-the-originals-inline-copies-and-function-static-guards-show-its-emission-passes-where-link7-scores-neither.md)
  were corrected in place, citing aud88.
- [*Payments both ways*](../symptoms/2026-11-26-1812-a-count-payment-adds-only-what-pc-has-and-may-remove-a-dwarf-declared-member-pc-lacks-though-the-original-probably-had-it-as-an-unused-inline.md)
  (pay, aud86). A payment adds only what PC has (sa_modern#3905, decompiling.md:3768) and may remove DWARF-declared members PC
  lacks (sa_modern#3949, sa_modern#3905, sa_modern#4122, sa_modern#4125). The caveat: libGTASA's line spacing says those members probably had bodies.
- [*Per-key shifts*](../symptoms/2026-11-26-1812-a-header-edit-moves-only-the-count-keys-that-see-it-so-measure-each-key-with-cwprobe-instead-of-assuming-every-reader-shifts-alike.md)
  (tcp, gpd, ibp). IsBopping's move moved six keys, not every TaskCar.h reader's. Measure with cwprobe.
- [*Pass-mates and the census floor*](../symptoms/2026-11-26-1812-a-function-the-original-also-held-with-pass-mates-on-both-sides-in-our-order-and-libgtasas-has-no-definition-order-lever.md)
  (cen2, aud87, rdr). 21 of the 37 are held in the original with pass-mates on both sides, and have no lever.
- [*Inlining a later function holds the caller*](../symptoms/2026-11-26-1812-inlining-an-own-function-defined-later-in-the-file-makes-the-caller-wait-as-calling-it-does.md)
  (mag). AECollision's ReportObjectDestruction, and StencilShadows' Magnitude users.
- [*The original held Magnitude too*](../symptoms/2026-11-26-1812-the-original-held-cvector-magnitude-too-its-only-copy-4082c0-is-late-in-streamings-run-so-freeing-it-would-misplace-its-110-callers.md)
  (mag). 4082c0 is late in streaming's run, and freeing it takes link7 from 37 to 148.
- [*RequestModel calls RequestTxd*](../symptoms/2026-11-26-1812-the-originals-requestmodel-calls-requesttxd-and-no-streaming-h-placement-of-a-precompiled-body-comes-after-a-caller-defined-after-the-whole-pch.md)
  (mbo, sa_modern#4199).
- [*Member order from copies*](../symptoms/2026-11-26-1812-a-units-head-copies-of-its-own-classes-inlines-give-the-originals-member-order-inside-the-class-where-libgtasa-and-pc-can-differ.md)
  (mbo, gpd, ibp), with mbo's evidence that Pad.cpp's nine were Pad.h inlines.

**Decided.** Nothing was tagged or untagged here. The two corrected files quote or keep the old wording and say what
was wrong with it, citing aud88 and sa_modern#4206. Main's gamelogic.cpp:2-8 still has the "first header" wording. It is a source comment, so it's
left for a sa_modern#3750 pass (a comment-only change, as sa_modern#4206 was for Radar.cpp).

**Next.**

- aec's result: what held AECollisionAudioEntity's PlayBulletHitCollisionSound in the original's pass 2. If that's
  found, libGTASA's definition order places the rest of the unit, ReportWaterSplash(CPhysical*) included (mag).
- StencilShadows' GetStencilShadowDistSq pair: both TransformIntoWorldSpace's call and the inlined Magnitude hold them.
  pcw freed TransformIntoWorldSpace with an unbacked include move, and Magnitude's hold is the original's own, so
  neither has a lever yet.
- The census floor: 21 held in the original (6 code-less). Only new evidence about what the original's text held them
  with would move them.
- For the maintainer, the config changes no pass can make:
  - text.cpp's naming artefact: 69f510, 69f640, 69ffa0 and 69ffd0 are byte-identical and unreferenced. Naming them
    CKeyArray::Unload, CData::Unload, ~CKeyArray and ~CData takes text.cpp from 2 to 0 (inc);
  - config/functions.csv's 486840 `DrawDebugCube` is probably DrawDebugSquare: it is 336 bytes, the size of
    DrawDebugAngledSquare (486990), and the empty cubes are nullsub_86 and nullsub_241 (s5c).
- gtasa-windows-matching#17's tools-side alternative, the maintainer's: build script9.cpp alone against precompiled.h minus specialfx.h.
- The nine Pad.h inlines (mbo's report, pay's note): +18 symbols per Pad.h reader. Pad.h's own reserve of 41
  PC-absent symbols covers the count, but the Pad.cpp callers would need rewriting, RightStickJustMoved is a real tail
  call, and LeftShoulder1Down would lose its copy. Untagged, so a lead.
- Also open: StopBopping's move needs a backed +1 ahead of Camera's keys (tcp found none in TaskCar.h); sa_modern#4199's two
  leads; D3D9CUBEFORMATSET's comment (main's d3d9dxttex.c:658-662) still doesn't record Q2's acceptance.
