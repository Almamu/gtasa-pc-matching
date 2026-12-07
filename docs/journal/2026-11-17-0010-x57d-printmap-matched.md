# 2026-11-17: x57d, CMenuManager::PrintMap matched (FAKEMATCH gtasa-windows-matching#14)

**Claimed:** only 575130 on sa_modern#181 (x3 released it at 23:07Z). Stacked on sa_modern#2961 (open), whose branch is merged in.

**Matched:** `CMenuManager::PrintMap` (575130), with every invented part tagged under gtasa-windows-matching#14:

- seven `KeepIt(i);` probes at the top of the section test's block (the test's and the CRect's last `$T`s move to
  1057/1061, a new c1 pool), which turns sa_modern#2803's "12-13 fewer late temps" into "7 more" (cvt(j + 1) at tv1553-1554);
- the section loop back to Android-style `for` loops (+2, sa_modern#2961's do-whiles are gone) and the zoom's two
  `(MAP_OFFSET_ - 140.0f)` brackets back (+2), both tagged since they're load-bearing;
- three more float brackets ahead of the test (`(NEW_MAP_SCALE / 6.0f)`, `(NEW_MAP_SCALE / 5.0f)`, xxx's argument);
- the early slots for them: the zone loop as do-whiles (4) and the legend's second loop as a guarded do-while
  (symptom 2026-11-17-0010).

**Measured, not kept** (build/x57d, x3c's lv.py and feas.py, tvhook and the pool replay, both restored):

- `float fEdge; if (ScreenPos.x > (fEdge = MAP_OFFSET_X + 140.0f))` removes the zoom's `(MAP_OFFSET_X + 140.0f)` paren
  byte-neutrally (-1 tv each) but adds a c1 symbol (+1 on the late `$T`s). With 3 or more such locals the test's third
  `$T` moves into the late group, and then no tv works (T7 - T2 = 8 while tv7 - tv2 = 7).
- The first DrawRect's two parens are the CRect constructor's float parameters bound to int conversions; casts, float
  locals in the branch or `(fW = ...)` keep them; float locals ahead of `if (!status)` drop them but change the code.
- A scoped named CRect per branch is byte-neutral (+2 c1, no tv change).
- Compare reversals in the zoom chain or as `if (!x) ; else`: no change (the front end normalises them).

**Kit:** build/x57d (kit.py, v1-v19.py, pl.py for slack.py per variant).
