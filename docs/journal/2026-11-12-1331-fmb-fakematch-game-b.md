# FAKEMATCH cleanups, game code list B (fmB)

About 65 open `cleanup` issues in game code (the fmB list, units of open PRs and Camera.cpp left out). Each got the
plain form (usually Android's) on current main first, then a short search where a lever from the brief applied.

- Closed (10): sa_modern#1276, sa_modern#1129, sa_modern#1103 (no-op float casts: brackets or DEGTORAD, symptom 2026-11-12-1331), sa_modern#933 (Android's
  X, Y, Z order), sa_modern#537 and sa_modern#647 (Android's text, after header changes), sa_modern#916 (DrawRadarMask without `align(8)`), sa_modern#869
  (Android's middle with the product bracketed), sa_modern#724 (IsBeatInfoPresent as a `bool` returning
  `beatInfo && beatInfo->bBeatInfoPresent`: `&&` gives the full-eax `mov eax, 1` / `xor eax, eax` that an if/return
  bool doesn't, and the WinMain caller tests `al`), sa_modern#557 (the mike constants static again, by compiling the
  GetPositionRelativeToCamera draft outside NONMATCHING; its alias rows became `__local_` rows).
- Not closed, natural forms still off: sa_modern#1011, sa_modern#1051, sa_modern#994, sa_modern#983 (Android's case order plus each `pNextSubTask = X` as a
  `return`, 31 forms, all worse), sa_modern#972, sa_modern#887, sa_modern#831 and sa_modern#1270 (parentheses searches and natural locals), sa_modern#908, sa_modern#744,
  sa_modern#712, sa_modern#677 (only both-arm stores match), sa_modern#629, sa_modern#636 (16 pointer/array/ternary mixes), sa_modern#583, sa_modern#1736, sa_modern#491, sa_modern#873, sa_modern#798,
  sa_modern#769, sa_modern#738, sa_modern#719, sa_modern#859, sa_modern#1111 (32 MAX/sign/bracket forms), sa_modern#1751/#1029 (each redundant store removed singly), sa_modern#788,
  sa_modern#1525, sa_modern#614.
- sa_modern#664: `int32 index; ... index = 0;` placed just before the `pList` load (after the `gpAnimBlendClump` store) matches,
  as does `int32 index = 0;` there; Android's `= 0` among the top declarations doesn't. Still a statement-order lever.
