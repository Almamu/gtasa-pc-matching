# 2026-11-29: doc76, round 23: templates, header-inline places, generated members in include moves, multi-line moves, the merge model, sim4, and own at 0

**Done.** Docs for round 23, after doc75's
[round 22](2026-11-29-1051-doc75-round-22-the-merged-and-include-move-predictors-the-out-of-class-parse-place-a-copies-only-fit-short-of-exact-and-whats-left.md)
(#4370). This afternoon zsrv's agents went after the 7,919 bytes doc75 listed as having no form. They found causes
for all of them and backed forms for five: cover, carctrl, watercannon, handy's order, and AEWMADecoder's, which
needed a config row and which the maintainer's cpo7 landed. The maintainer's own4 landed the three invented forms the
user had accepted, so **no own function is out of place any more**. Four new symptom files and six extended ones.
Every merged PR below has the same bytes (build.py `matches`, 23343eaae1b8ec10). Image figures are
`build.py --link-only --link7`'s bytes differing, compact, each on its PR's own base.

| # | fleet | by | what | audit |
|-|-|-|-|-|
| #4371 | zsrv | gen2 | cover.cpp's formation.h after ModelInfo.h (Camera.h's `CCam()` becomes the first `??_H` user): copies 188 → 187, image 41,919 → 39,899 (-2,020) | none; gen2's own full gates ([7259119294](https://github.com/Almamu/gtasa-pc-matching/issues/3750#issuecomment-7259119294)) |
| #4372 | zsrv | mrg | carctrl.cpp's eight include lines, moved together: carctrl's copies 5 → 0, image 39,899 → 38,141 (-1,758) | aud141 ([7260110123](https://github.com/Almamu/gtasa-pc-matching/issues/3750#issuecomment-7260110123)): **PASS**, every line copies-only and needed |
| #4373, #4374, #4375 | maintainer | own4 | the cleanup issues (labels `cleanup` and `ai`) for forms T (Timer), A (TaskAnims) and S (StencilShadows) | — |
| #4376 | zsrv | wcn | watercannon.cpp's watercannon.h after Camera.h: copies -2, image 39,899 → 39,135 (-764) | none; wcn's own full gates ([7259754328](https://github.com/Almamu/gtasa-pc-matching/issues/3750#issuecomment-7259754328)) |
| #4377 | maintainer | own4 | T, A and S, each tagged `FAKEMATCH (#N)`: own 4 → **0**, image 38,141 → 32,361 (-5,780), `.bss` 0 of 473 differ | none; own4's gates ([7259792308](https://github.com/Almamu/gtasa-pc-matching/issues/3750#issuecomment-7259792308), [its entry](2026-11-29-1200-own4-the-last-four-own-functions-in-place-by-three-accepted-fakematch-forms.md)) |
| #4378 | zsrv | hdl | handy.cpp's definitions in libGTASA's DWARF order (= Android's, = ours before #3767): the same object and layout, but the order is now backed instead of fitted | none; hdl's own full gates ([7259798337](https://github.com/Almamu/gtasa-pc-matching/issues/3750#issuecomment-7259798337)) |
| #4379 | zsrv | tail | Vector.h's bodies after the class in libGTASA's order, free operators first (ColSphere's `operator*=` copy in place): image 31,597 → 30,693 (-904), no object worse | none; tail's own full gates (zsrv's scratch `fm/tail-result.txt`) |
| #4380 | maintainer | rmw | docs: the Remove* wrappers' waits have no backed cause; pathfind's invented form is re-measured ([its entry](2026-11-29-1806-rmw-the-remove-wrappers-waits-no-backed-cause-removepathregions-own-il-must-differ-and-removeanimations-wait-is-taskanims-side.md)) | — |
| #4381 | maintainer | cpo7 | 502ee0 is CAEWaterCannonAudioEntity::AddAudioEvent (gen2's lead), AEWMADecoder's Initialise after FillBuffer: copies 179 → 178, image 31,597 → 30,928 (-669) | none; cpo7's gates ([its entry](2026-11-29-1759-cpo7-census-the-bytes-outside-text-are-shifted-runs-pads-the-compact-gap-is-five-refusals-and-502ee0-is-addaudioevent.md)) |

The maintainer merged them all between 16:42Z and 18:27Z. The image steps add up exactly: 41,919 − 2,020 − 1,758 −
764 − 5,780 − 904 − 669 = 30,024, the figure measured below. Open now: the maintainer's rdx's #4383 (Radar's `.rdata`)
and the draft #4308. No-PR passes of zsrv's: tpl
([7258887293](https://github.com/Almamu/gtasa-pc-matching/issues/3750#issuecomment-7258887293)), hdi
([7259109766](https://github.com/Almamu/gtasa-pc-matching/issues/3750#issuecomment-7259109766)) and res
([7259460021](https://github.com/Almamu/gtasa-pc-matching/issues/3750#issuecomment-7259460021), #3751
[7259460355](https://github.com/Almamu/gtasa-pc-matching/issues/3751#issuecomment-7259460355)). cpo7's census of
243b43836 by owner and cause (#3751 [7259949826](https://github.com/Almamu/gtasa-pc-matching/issues/3751#issuecomment-7259949826),
and its entry above) found three things:

- the bytes outside `.text` are mostly nop pads in shifted runs, and they go with their run;
- every SecuROM refusal has a moved function as its cause, so securom.py needs nothing for the final link;
- the 1,546-byte compact-over-patched gap is five refused dual functions.

tail's result reaches the same conclusions from the other side, and adds that no object's shift cascades from an
upstream one.

**Counts** (doc76, fresh on main 848f2d52f = #4381, 18:30-18:38Z, serial; zsrv's scratch `fm/doc76/m2/` and
`fm/doc76/img2/`, kit `fm/doc76/kit/meas.sh` and `img2.sh`, doc75's with the paths changed; the same run on
5b06bb15b is in `m/` and `img/`). Figures in brackets are doc75's, on 57bca4b8d.

- **Build:** build.py `matches` (23343eaae1b8ec10) before the LINK 7 image, after it, and after the second image run.
- **Own functions:** `link7.py --compare` gives **0** of 11,747 out of place, in 0 of 473 objects (4 in 3). cen6's own
  column shows 1, but that's specialfx's static initialiser `_$E33`, which isn't an own function.
- **seq3:** **151** in 55 of cl's objects (165 in 63), plus 28 in four rpworld objects, the name-map artifact.
- **Census** (cen10's cen6.py): **177** copies out of order in 55 objects, 100 runs (188 in 63, 109). The biggest:
  streaming 41, AnimManager 14, Camera 11, script 10, entryexits 7, script10 6, script12 5, QuadTree 5. By cause:
  `pch-merge` 52, `fol-stub` 44, `stub-x` 16, `inhdr` 16, `inc` 10, `fol-own` 7, `tpl-x` 7 (Game 4, MemoryMgr 3).
- **Bytes in place:**
  - `.text` **0x425523 of 0x42afd9 (99.47%)** (0x422ec2, 99.24%); the first byte off is still at 404330 (Physical's section);
  - `.rdata` **0x47b87 of 0x47eda (99.71%)** (0x47b1f); the first byte off is still at 8665c0 (Radar.obj, rdx's #4383);
  - `.data` and every other section 100%.
- **Objects at the original's address:** `.text` **828** of 883 (820), `.rdata` 340 of 341, `.bss` 349 of 349.
- **Strict** (cen7's `strict.sh` steps: the real link, then aud121's strict.py):
  - all objects: **19,925** of 20,759 at the original's address (19,791), **18,853** byte-exact (18,586);
  - cl's objects: **15,031** of 15,865 at address (14,897), **14,480** byte-exact (14,213);
  - 0 suspect, 0 unverified.
- **Other:** COMDATs from another object's run 0 of 16,173; 20 of the SecuROM pass's 204 functions off their address
  (unchanged); data-coverage 0x0 of asm/'s 0xc3.
- **LINK 7 image:** **30,024** bytes differ against the compact exe and **28,478** against the patched one (41,919
  and 40,373):
  - by section: `.text` 29,198, `.rdata` 760, `.data` 66;
  - the SecuROM pass refuses **13** of the compact exe's functions (14): 405fa0, 4072e0, 407dd0, 40a150, 440b90,
    444530, 44de00, 44e1a0, 452090, 4650a0, 4650f0, 4652d0 and 4654b0;
  - it refuses **1** of the patched exe's (2), 44de00, which it refuses in both;
  - the compact-over-patched gap is still 1,546.

  The command leaves LINK's image in `build/gta_sa_original.exe`, so build.py ran again after it, ending `matches`.
  The biggest objects (imgattr, cen11's kit): pathfind 5,177, Bmx 2,821, script 1,742, IplStore 1,545, streaming
  1,357, Camera 1,156, handy 938, script12 926, QuadTree 840, Game 829.
- **Issues:** **35 open** (gh, 18:13Z): 28 FAKEMATCH issues (#4373, #4374 and #4375 are new), #2746, #3296, #3736,
  #3739, #3740, #3741 and #3750. `git grep 'FAKEMATCH (#' -- src` gives **46** lines across 28 issues (41 across 25).
  Open PRs: #4308 (draft) and #4383.

**Learned.** New, all 2026-11-29-1813:

- [*cl 13 writes every template instance at the unit's end, and its later passes walk held own functions and instances in one key order*](../symptoms/2026-11-29-1813-cl-13-writes-every-template-instance-at-the-units-end-and-its-later-passes-walk-held-own-functions-and-instances-in-one-key-order-so-games-run-reads-as-passes-pcs-bodies-cant-hold.md)
  (tpl): TI1-TI4 with the a2 black box, the block-scope declaration (B1), and Game.obj read as passes. The original
  held three functions that PC's bodies can't hold; the invented form is out 4 → 0.
- [*A header inline's copy moves only with its body's parse place or a hold*](../symptoms/2026-11-29-1813-a-header-inlines-copy-moves-only-with-its-bodys-parse-place-or-a-hold-and-a-precompiled-getter-holds-an-in-class-caller-only-below-a-small-il-gap-so-handy-and-script12-have-no-source-form.md)
  (hdi): HD1-HD3; handy's 612-byte `.pch` window, which 7 `.pch` contents miss, and hA (-982); script12's Timer.h gap,
  swept tree-wide.
- [*A header first reached through a parent takes the parent's place*](../symptoms/2026-11-29-1813-a-header-first-reached-through-a-parent-takes-the-parents-place-so-some-copy-runs-need-several-include-lines-moved-together-and-a-single-line-search-cant-see-them.md)
  (mrg, aud141): M2, carctrl's steps, the per-line table, and pair4.py's 202 candidates.
- [*An implicit virtual destructor nothing else refers to is written right after `??_G`*](../symptoms/2026-11-29-1813-an-implicit-virtual-destructor-nothing-else-refers-to-is-written-right-after-g-and-a-waiting-anchor-brings-its-whole-group-so-sim4-predicts-our-order-but-for-116-of-25780.md)
  (res): R1-R6 with their black boxes, and sim4's table (302 → 116 against ours, 278 → 204 against the original).

Extended:

- [the generated-member file](../symptoms/2026-11-29-0628-a-compiler-generated-member-is-written-after-the-declaration-holding-its-first-user-h-is-one-helper-per-unit-and-a-call-to-a-held-inline-holds-its-caller-even-uninlined.md)
  (gen2): **a correction**. imp2's "every move changes cover.obj's `.bss`" was a measurement slip, an overwritten
  scratch `base.obj` from a PCHMODE=none run. Also #4371's gates, G1r, and AEWMADecoder's misattributed 502ee0
  (#4381).
- [the one-`.pch`-order file](../symptoms/2026-11-26-1438-the-originals-precompiled-inline-copies-fit-one-pch-order-but-ours-cant-take-all-of-it-because-our-units-il-is-shorter.md)
  (mrg): our merge has no second rule (67 of 68 rows). The original's 643 pairs agree with each other, but no single
  `.pch` order fits them with our IL. TaskGoTo's GetCoors is a case of it.
- [the cross-audit file](../symptoms/2026-11-29-0628-a-cross-audit-of-the-other-fleets-merged-prs-runs-each-squash-against-its-parent-and-reads-a-fitted-order-against-libgtasas-definition-lines.md)
  (hdl): a fitted order replaced by the backed one gives the same object, and why the five held functions stay held.
- [the copies-only grading file](../symptoms/2026-11-28-1901-an-include-line-is-copies-only-when-the-originals-run-has-that-headers-own-copies-there-and-il-only-when-it-is-there-for-byte-room.md)
  (wcn): watercannon's run disassembled before landing.
- pred4's and pred3's files: "used up" holds only for single lines, and sim4 now supersedes sim3. The sim4 file
  also points at res2's sim5, which is still running (zsrv's scratch `fm/res2-result.txt`: 116 → 24 against ours),
  and at its reader bug: a line-record byte 0x26 was read as a reference in every IL reader.

**Decided.** One ruling: the user accepted own4's T, A and S as FAKEMATCH (via the maintainer, ~17:00Z; own4's claim
[7259533863](https://github.com/Almamu/gtasa-pc-matching/issues/3750#issuecomment-7259533863) cites the request,
[7251114937](https://github.com/Almamu/gtasa-pc-matching/issues/3750#issuecomment-7251114937)). They landed as #4377
under #4373-#4375, which closes #4308's condition of 0 own functions out of place. There's been no new comment on #3296
since 06:50Z (checked 18:40Z). The merges of #4371, #4372, #4376, #4378 and #4379 confirm two things. A copies-only line goes
in untagged with a layout comment (12:43Z), including several lines moved together. And a backed order may replace a
fitted one with no change in bytes.

**Waiting on a yes or no: the invented forms already measured** (don't redo them). The bytes are each object's on
848f2d52f:

| object | bytes now | form | measured | asked in |
|-|-|-|-|-|
| pathfind | 5,177 | stw's s3: a dead RemoveScript reference in RemovePathRegion, replacing #4216's Shutdown block | -5,157 (stw, on 87449dc22); rmw's re-measure on 243b43836 -5,149, but it costs AEPoliceScanner's 4e6f60 8 bytes in every spelling, so it needs a count payment too (#4380) | #3751 [7251592795](https://github.com/Almamu/gtasa-pc-matching/issues/3751#issuecomment-7251592795) |
| Bmx | 2,821 | nof's two out-of-class bodies at the end of Bmx.cpp (also Vehicle's GetHeightAboveRoad) | -2,821 | #3750 [7253436349](https://github.com/Almamu/gtasa-pc-matching/issues/3750#issuecomment-7253436349) |
| handy | 938 | hdi's hA: GETANIMHIERARCHYFROMATOMIC's body in handy.cpp after cbsCalcMeanBSphereCenterCB (an inline outside its header) | -982, own = | #3750 [7259109766](https://github.com/Almamu/gtasa-pc-matching/issues/3750#issuecomment-7259109766) |
| Game | 829 | tpl's Android order plus three dead references (WP5's file) | out 4 → 0, about the object's bytes | #3750 [7258887293](https://github.com/Almamu/gtasa-pc-matching/issues/3750#issuecomment-7258887293) |
| 2dEffect | 726 | CEffectUserList's constructor by hold-steering | about the object's bytes | #3296 [7252097236](https://github.com/Almamu/gtasa-pc-matching/issues/3296#issuecomment-7252097236) |
| AEAmbienceTrackManager | 488 | its constructor by hold-steering | about the object's bytes | #3296 7252097236 |
| CutsceneMgr/weather (pchz) | | CutsceneMgr.h and weather.h last in the `.pch` | -1,263, +1 copy | #3296 7252097236 |

That's about 11 KB of objects. The forms for TaskAnims, StencilShadows and Timer have landed.

**What's left of the no-form 7,919 bytes.** cover, carctrl, watercannon and AEWMADecoder are in place (AEWMADecoder
through config, #4381), and handy's order is backed. handy's
GETANIMHIERARCHYFROMATOMIC, script12 and TaskGoTo have causes but no source form: each needs the original's
precompiled content for that unit (#3751). Game has a cause and only the invented form.

**Next.**

- The yes/no questions in the table above. For s3, the 4e6f60 payment comes first.
- An audit of #4379 (tail's Vector.h, merged without one). It changes every `/Yu` unit's copy order for CVector's
  operators, so re-measure any PR that was measured without it on top of it.
- tail's Vector2D.h sub-order b (Radar 1 → 0 predicted) moves `/=` out of the class, which adds symbols to the `.pch`
  stream: measure Camera and Stats first. Radar is rdx's (#4383).
- res2's two-line PedGroup.cpp move (PedAttractor.h ahead of Events.h, claim
  [7260140390](https://github.com/Almamu/gtasa-pc-matching/issues/3750#issuecomment-7260140390)) and its sim5. Both
  are still running, and the outcome isn't in its result file yet.
- pair4.py's two other hits: TaskCar's Vehicle.h + Route.h (`.bss` changed under wp4's line) and taskallocator's (+13
  bytes). TaskCar's Vehicle.h is in cpo7's WP-V, and AEStaticChannel_PC's `??_E` (422 bytes, tail's single-move lead)
  is in its WP-G (#3751 [7260354499](https://github.com/Almamu/gtasa-pc-matching/issues/3751#issuecomment-7260354499)).
  Those are the maintainer's packages, so coordinate on #3751 first.
- sim5's 24 left against ours, and the 0x26 line-record fix in the other IL readers.
- The `.pch` question for #3751, with mrg's evidence that pairs agree and placements don't: script12, handy, TaskGoTo,
  the Timer.h accessor rows (carai, cheat, record, AERadioTrackManager) and CutsceneMgr's.
- Carried: imgattr's charging of `.text$x`/`.text$yc`/`.text$yd` bytes to the last `.text` symbol (tail's note; should
  be by funcinfo owner); #4349's stale body; TaskGoTo.cpp:3's repeated ColSphere.h; seq3.py's name map; Camera's
  count-blocked Syphon move.
