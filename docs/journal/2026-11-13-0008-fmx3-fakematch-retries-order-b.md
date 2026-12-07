# 2026-11-13: FAKEMATCH retries with the new rules, list B (fmx3)

**Done:** went through `nearmiss/fm-orderB.tsv` (34 issues), skipping units our open PRs touch (sa_modern#2019, sa_modern#2088, sa_modern#2090,
and Almamu's sa_modern#2063), issues they reference (sa_modern#1622, sa_modern#628, sa_modern#1692), the closed sa_modern#1848, the RenderWare ones retried under VC6
today (sa_modern#1937, sa_modern#1877), and those with no rule to test (sa_modern#1062's unnamed packets, sa_modern#1712, sa_modern#712, sa_modern#800/#687, sa_modern#551/#908, sa_modern#1803,
whose weights need the logging compiler).

- Closed with the local explained: sa_modern#1191 (`CStats::DecrementStat`'s fNew, measured in a scratch unit), sa_modern#941
  (`CWaterLevel::TestTriangleToGetWaterLevel`'s 1 - AlongX, multiplied in deep on the x87 stack, PR sa_modern#2084's rule), sa_modern#729
  (the ATan2 sites in `CPedIK`: y before x, right-to-left arguments), sa_modern#836 (the interior angle, stored and pushed as a
  float local; the heading local went), sa_modern#568 (`TheText.Get` before any push), sa_modern#744 (the int slot local).
- Partly: sa_modern#779 (PrintMessages' pText locals; the pGarage ones stay).
- Tried, not closed: sa_modern#983 (Android's FORCE_PED_OUT place with the PC-only cases at all 10 positions: 165 each), sa_modern#492
  (flag forms 310-339), sa_modern#454's PedGeometryAnalyser sites (4-8), sa_modern#1092 (31-205), sa_modern#1328 (10), sa_modern#1590 (2-44).

**Learned:** docs/symptoms/2026-11-13-0008. `try-func.py <scratch.cpp>` with no address compiles any file to
`build/src/*.obj`, a way round the hanging logging compiler for quick measurements.

**Next:** sa_modern#551/#908 (a named CMatrix in a block passes its slot to operator=) may be the class-typed case of the same
idea; sa_modern#1803's while loops need the inline weights logged.
