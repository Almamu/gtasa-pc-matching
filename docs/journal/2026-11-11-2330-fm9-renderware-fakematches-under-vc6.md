# 2026-11-11: fm9, RenderWare FAKEMATCH tags under VC6

**Done**
- Went through the FAKEMATCH tags on matched functions in the RenderWare files built with VC6 (sa_modern#1832), not those on
  `config/renderware-cl13.txt` and not the drafts, trying the plain form of each with VC6. 26 tags come off: sa_modern#563 (five
  argument copies), sa_modern#642, sa_modern#674, sa_modern#521 (two loops), sa_modern#440 (the two matched loops), sa_modern#967 (D3D9lights.c, wrldpipe.c and
  `LastMaterialFlags`), sa_modern#1055 (the caps statics and the redundant `NULL`), sa_modern#649, sa_modern#763, sa_modern#473 (`RpWorldRemoveAtomic`,
  `RpWorldRemoveLight`, and a stale tag on `WorldAttachAtomicSphere`), sa_modern#822 (`_ReqSearch4Cluster`'s local) and sa_modern#1788.
  sa_modern#458's tag in bacamera.c no longer covers `CameraUpdateZShiftScale`, now static. sa_modern#642, sa_modern#674, sa_modern#521, sa_modern#649, sa_modern#763, sa_modern#1055
  and sa_modern#1788 have no tag left.
- sa_modern#1839 (rw14) had already taken back sa_modern#458's p2heap and babinary helpers, sa_modern#821's `splitBlock`, sa_modern#501, sa_modern#805, sa_modern#1771 and
  sa_modern#685 while this was under way; this branch was rebased onto it.

**Learned**
- See docs/symptoms/2026-11-11-2330-vc6-needs-no-argument-copies-do-whiles-or-extern-file-statics.md. VC6 reuses an
  argument's slot by itself, keeps constant-count loops as loops, reloads file statics as the SDK's objects need, and
  inlines a plain function wherever it's defined in the file. It still doesn't inline `_rwD3D9LightDirectionalEnable`
  without `__forceinline`.
- Most of what's left is a helper that's static in the SDK's object but only drafts call it, so the matching build
  would drop it (sa_modern#475, sa_modern#457, sa_modern#794, sa_modern#850, sa_modern#1649, sa_modern#822's list, sa_modern#495, d3d9rendst.c's setters): those come off as their
  callers are accepted. `ReallocAndFixupSuperBlock` (p2define.c) matches as a static in the draft build.

**Next**
- Once the drafts calling them are accepted, make sa_modern#475, sa_modern#457, sa_modern#794, sa_modern#850, sa_modern#1649, sa_modern#822, sa_modern#495 and sa_modern#1032's
  `D3D9VertexElementSortCB` helpers static.
