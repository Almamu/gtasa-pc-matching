# 2026-11-14: fmD, the D-class FAKEMATCH issues retried after the header switches

**Done**
- Retried the plain form (Android's text) of the D-class issues from sa_modern#2487's triage on baa701692, after CMaths::Min/Max's
  if/else (sa_modern#2435), CVector form A (sa_modern#2465/#2473) and CPlaceable::GetPosition's if/return (sa_modern#2520), CVector/CPlaceable users
  first: sa_modern#454, sa_modern#798, sa_modern#1153, sa_modern#1162, sa_modern#1163, sa_modern#1164, sa_modern#1328 (42f3c0), sa_modern#1689, sa_modern#1691 (6daf00, 6dd130), sa_modern#1985, sa_modern#2012, sa_modern#2038,
  sa_modern#2101, gtasa-windows-matching#1, sa_modern#2116, sa_modern#2149, sa_modern#2151, sa_modern#2165, sa_modern#2182, sa_modern#2206, sa_modern#2237, sa_modern#2244, sa_modern#2269, sa_modern#2302, gtasa-windows-matching#2, sa_modern#2331, sa_modern#2335, sa_modern#2344, sa_modern#2351,
  sa_modern#2403. Skipped: issues with a claim or reply in the last 6 hours (sa_modern#628, sa_modern#1766, sa_modern#2103, sa_modern#2264, sa_modern#2371, sa_modern#2155 via sa_modern#2345 on
  the same function, sa_modern#2518), and Camera.cpp, PlayerPed.cpp and TaskPlayer.cpp, whose source sa_modern#2522 changes.
- None matches in its plain form; none closes. Each issue has a comment with what its plain form gives now.
- sa_modern#1985 narrowed: CAutomobile::ProcessSuspension (6afb10) gets Android's `bool bRealWheel = true;` (the DWARF's local at
  11352, which ours had dropped) and `GetMatrix().GetForward()` in fForwardSpeed (ours read `m_pMat`). The two only match
  together; the unbracketed DotProduct helper for the roll test is still the tag.

**Learned**
- Moved by the switches, but not fixed:
  - sa_modern#454: Android's text is 4 bytes off in each function (it was 8). MagnitudeSqr's and Magnitude2D's sums now match, and
    only the loop DotProduct's y term loads its operands the other way round. Unused-int counts 0-47 don't fix it. Inlining
    the sum into the `if` (dropping the DWARF's `const float f`, and Android's `dot`) matches both functions, so the
    original has one paren node fewer round the loop's sum, or the same thing done another way.
  - sa_modern#1689: Android's text (no nRand, no pads) is now off only by the narrowing (`test al,3` for `and eax,3; test al,al`).
    The four pads now only pay for nRand's symbol (4-6 mod 8 with nRand). The DWARF has no local there.
  - sa_modern#2302: without the six bracket pairs, only one load is scheduled differently (2 instructions).
- Unchanged in kind: count tags sa_modern#1153 (3, 11, 27, 35), sa_modern#1328 (3), sa_modern#2101 (20-24), sa_modern#2351 (9 or more), and gtasa-windows-matching#1 (no count
  of ints alone); the commute ties sa_modern#1162, sa_modern#1164, sa_modern#2038, sa_modern#2116, sa_modern#2182, sa_modern#2335; and the larger ones.
- A whole-function variant batch (helpers/gp3b/bt.py, about 3 s a variant) plus an unused-int screen is a quick way to
  re-measure a tag after a header change: build/fmD/v*.py and scr.py in the fmD worktree.

**Next**
- sa_modern#454: find what makes the loop's `const float f = DotProduct(...) + ds[i]` lose a node in the original (both functions
  show it, so the cause is shared, probably in a header).
- sa_modern#1689: a spelling of the `& 3` test that narrows without adding a symbol.
