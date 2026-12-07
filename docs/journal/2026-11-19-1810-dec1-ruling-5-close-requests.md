# 2026-11-19: dec1, the maintainer's ruling 5 on gtasa-windows-matching#16: the class A close requests

**Done:** comments only. The `FAKEMATCH` tags of sa_modern#563, sa_modern#614, sa_modern#877, sa_modern#973, sa_modern#1032 and sa_modern#1772 become plain notes. Each note
says what the form is and what shows it's the original's, from zsrv's fmtri triage (class A, 2026-11-14) and the
issues' later notes. sa_modern#821 was already untagged and closed by fm8's sa_modern#3462.

- **sa_modern#563** (d3d9vertexdeclaration.c's per-case `dst = mem;` copies). Under VC6 9044, the SDK object's compiler,
  stepping `mem` itself or `mem + i * stride` is measured wrong (300 and 44 instructions off).
- **sa_modern#614** (`CCarFXRenderer::InitialiseDirtTexture`'s alpha self-assignment). Only a store of the byte's own value
  leaves the original's dead pointer (fmE2), and libGTASA's rows have room for the statement at line 261 (solo9).
- **sa_modern#877** (`CBoat::PreRender`'s test for 8 and constant stores). cl 13 doesn't peel the loop, and clang's unrolled
  copy can't say otherwise.
- **sa_modern#973** (TimeCycle.h's Green before Red). With libGTASA's flat sum, the commute log's ranks give the original's
  call order only with this declaration order.
- **sa_modern#1032** (`_rwD3D9LightsEnable`'s if around a do-while). A for, a while and an if around a for are all measured
  wrong under VC6 9044.
- **sa_modern#1772** (`_rwCPUHave3DNow`'s signed and). Every unsigned form gives a `shr` under VC6 9044.

The bageomet.c site under sa_modern#563 (`RpGeometryStreamRead`'s stream copy) isn't covered by the triage, and libGTASA's
DWARF contradicts it (rwdw). So it moves to a new cleanup issue, sa_modern#3467, and keeps its tag.
