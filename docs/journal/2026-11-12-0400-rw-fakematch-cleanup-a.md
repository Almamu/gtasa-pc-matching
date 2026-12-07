# 2026-11-12: RenderWare FAKEMATCH workarounds re-tried under VC6 (rwfa)

**Done**
- Went through twenty open cleanup issues mentioning RenderWare and retried the natural form of each workaround that was
  only there for cl 13, on the whole file, with the full build.
- Removed: `WorldSyncCamera`'s `__forceinline` (baworobj.c, sa_modern#473's last one), `HAnimHierarchyUpdateFramesOnly`'s (rphanim.c
  draft, sa_modern#805's last one) and `_PropagateDependenciesAndKillDeadPaths`'s (p2dep.c draft, 0x4c0 -> 0x3ff bytes against
  0x390). `_MyEnumPipelineClustersCallBack` (p2dep.c) and `StatsAdd` (palquant.c) are `static` again, as in the SDK.
- Already gone on main: sa_modern#685 (`_rtDictSchemaInitDict` external and matching), sa_modern#1771 (rtanim's `auto_inline`).

**Learned**
- Most of what's left of the "external static" workarounds (sa_modern#458, sa_modern#756, sa_modern#822, sa_modern#1649) isn't a cl 13 problem any more: VC6
  passes a static's arguments on the stack, but a static that only a draft calls out of line isn't emitted in the matching
  build, and VC6 inlines it into the compiled callers (as the original does), so the accepted copy would have no code.
  They go once the calling draft matches.
- cl 13's "knows the callee's registers" effect is gone too: palquant's `ExtractNodes` matches under VC6 with
  `RepresentativeColor` compiled ahead of it. `FindBestCut` still needs `addvolume`'s body compiled.
- Android's forms still don't match under VC6 for sa_modern#438 (bastream's result shapes), sa_modern#446 (`= FALSE`, 2 bytes), sa_modern#496 (one
  `cpNew = NULL`), sa_modern#523 (one expression, 14 bytes) and sa_modern#529 (`hierarchy = NULL` at `[ecx + eax]`): these look like the
  SDK's source rather than cl 13 workarounds. Each marker says so now.

**Next**
- d3d9device.c moved to VC6 in sa_modern#1906, after this task was written: sa_modern#993's file statics and `__asm` blocks may go now.
