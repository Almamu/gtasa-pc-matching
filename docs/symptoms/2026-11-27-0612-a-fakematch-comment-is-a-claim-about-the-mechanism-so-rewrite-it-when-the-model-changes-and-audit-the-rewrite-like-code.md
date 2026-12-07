# A FAKEMATCH comment is a claim about the mechanism, so rewrite it when the model changes and audit the rewrite like code

Family: tools

**Symptom:** a pass starts from a tag's comment and chases a mechanism that a later pass has already corrected. The
comments were written when each tag was added, and the models moved on: Ropes.cpp's notes credited sa_modern#4067's four
invented locals with an effect on Update's numbering, which rd2 found absent from libGTASA's DWARF (rd3 reverted them in
sa_modern#4226). d3d9raster.c's gtasa-windows-matching#13 comment had rgc's "cl 13 folds a plain local copy of the global away first" after rgx had
narrowed it. ProjectileInfo.cpp's gtasa-windows-matching#10 notes listed the class V `bool b = true; if (b)` among the closest readable
forms, though it's a stand-in like the tag. babinwor.c's gtasa-windows-matching#11 comment named the wrong arm. And history lines for
closed issues, carctrl.cpp's "two FAKEMATCH (sa_modern#2730) parts" and CustomCarEnvMapPipeline.cpp's sa_modern#2659 line, matched
`git grep 'FAKEMATCH (#'` as if they were live tags.

**Try:** a comment-only sweep that states each tag's current mechanism, then an audit of the sweep.

- **The sweep** (tgc, sa_modern#4222): 17 tag-comment sites in 14 files, each rewritten to the mechanism of the newest
  measurement, the closest readable form and its distance, and the comment ID it comes from. History lines say
  "tagged under #N" (or the usual "(was FAKEMATCH #N)", 344 lines in src on main) so the grep doesn't list them.
  Comment-only is checked, not assumed: the comment-stripped text (`gcc -fpreprocessed -E -P -x c++`, whitespace
  removed) is identical to the base's for every file, each file keeps its line count so no docs cite moves, build.py
  `matches`, and try-func passes on every touched file. Sites another pass was working on (gtasa-windows-matching#18, sa_modern#4199, dwl's
  functions) were skipped.
- **The audit** (aud97, sa_modern#4225): check every cited comment ID is on the issue the comment names, and every mechanism
  and number against the newest comment on the issue. 13 of 17 were right. Four were fixed, comment-only: the gtasa-windows-matching#3
  sentence (main's d3d9rendst.c:1471-1473), the gtasa-windows-matching#13 fold rule as rgx refined it (main's d3d9raster.c:1007-1009: a copy
  folds only when all its uses stay in its block, and the readable later use spills it, 141 lines), gtasa-windows-matching#10's stand-in
  moved out of the readable list (main's ProjectileInfo.cpp:467-469; the closest readable form is no level, 2659 bytes),
  and gtasa-windows-matching#11's arm (main's babinwor.c:726: the left world arm, cross-jumped with the left plane arm's tail). One cited
  ID was on another issue (v6s's 7207839802 is on gtasa-windows-matching#15, not sa_modern#3039), in the PR body only.
- **Count the live tags with the grep after each sweep**: `git grep 'FAKEMATCH (#' -- src` gave 34 lines across 20
  open issues after sa_modern#4222 and sa_modern#4221, and gives 30 across 18 on main (e7ada0d62), after sa_modern#4226, sa_modern#4227 and sa_modern#4228 removed
  sa_modern#2739's, sa_modern#3039's and the Debug.h gtasa-windows-matching#18 lines. A few hits are function-header mentions rather than sites (gtasa-windows-matching#14's
  Frontend.cpp, gtasa-windows-matching#12's Vehicle.cpp, gtasa-windows-matching#9's replay.cpp, gtasa-windows-matching#5's `rhs_join:` marker).

A comment that names a removed issue without the tag word drops the function from `line-diff --fakematch` (dx2's
"tagged sa_modern#3039" in d3d9dxttex.c's notes). That's what a closed tag should do, and it's why the wording of history lines
matters.
