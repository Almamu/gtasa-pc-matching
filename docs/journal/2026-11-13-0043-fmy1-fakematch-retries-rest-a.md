# 2026-11-13: FAKEMATCH retries, the rest of the open list, part A (fmy1)

**Done:** went through `nearmiss/fm-restA.tsv` (52 issues), skipping issues filed by others in the last day (sa_modern#1893,
sa_modern#1973, sa_modern#2012, sa_modern#2035, sa_modern#2062), pads, static helpers and tools (sa_modern#2086, sa_modern#1602, sa_modern#853, sa_modern#457, sa_modern#438, sa_modern#967, sa_modern#1032, sa_modern#1525, sa_modern#775,
sa_modern#533), count-fragile sa_modern#1157, and units our open PR sa_modern#2019 touches (Renderer.cpp sa_modern#808, Vehicle.cpp sa_modern#1163). Eight closed, no
code generated differently anywhere:

- Explained by the asm, tag removed (new symptom 0042, cl doesn't add a store or an op the source lacks): sa_modern#1011 (a second
  store of -100 on the no-flat-tyre path), sa_modern#1051 (`or dl, 1` is an |=), sa_modern#887 (the extracol path cross-jumps to the
  flag's `= 0` store before the loop; the /J half went with sa_modern#2091), sa_modern#925 (`dec ecx; jne` on a copy is a switch's
  dispatch), sa_modern#1400 (cl keeps the two initialising stores in source order, loop's first).
- A named local, by sa_modern#2093's stored-and-pushed shape: sa_modern#994 (TurnBody's heading), sa_modern#703 (Trailer's angle: a fresh
  `float fAngle = PropRotate;` now matches, where it didn't on 2026-11-11).
- sa_modern#873: ComputeTargetPoint takes Android's `FromAdd(vOffset, pos)` with the offset's components stored one at a time
  (sa_modern#2090's constructor-argument order); cl folds the `+ 0.0f`, so z is copied. Its other two parts were already done.

**Tried, not fixed:** sa_modern#1261 (DotProduct in Fire's riot block: Android's call either way round, a Forward local or
reference, the local declared earlier, `dot` declared first, the call inside the test are all 6 bytes or worse; only
the written-out sum matches, and also as `x + (y + z)`), sa_modern#942 (Android's temporary is 113, `CVector vecResult =
CMatrix(...) * In;` and a named matrix at function scope ~102; the original reloads the matrix with lea after loading
`In` into eax, so the constructor's returned this isn't used), sa_modern#1095 (Android's form is 0x350 against 0x360).

**Learned:** before retrying a FAKEMATCH, check whether the asm executes the workaround's statement itself (a second
store, an `or`, a cross-jump to a store, a switch's dec chain): cl doesn't invent any of them, so the statement is the
original's. Where the asm only shows a side effect (a removed dead store, an EH state, a register choice), it isn't.
