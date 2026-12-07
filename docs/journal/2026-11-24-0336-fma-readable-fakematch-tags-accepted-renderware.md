# 2026-11-24: FAKEMATCH tags accepted as readable, RenderWare (fma)

**Done.** Step 1 of the maintainer's FAKEMATCH ruling of 2026-11-24 ("right bytes and readable code are enough; how
the original's text looked doesn't matter"): every open tag in `src/` classified readable or unreadable (280 live tag
lines in 149 files, about 108 open issues), and the readable ones accepted, comments only, one pull request per folder
group. This one is `src/RenderWare`. An accepted tag's comment keeps what still helps a reader (why a bracket or a
helper is there for the bytes) under an "Accepted as readable (maintainer, 2026-11-24; was FAKEMATCH #N)" line, or
becomes a short plain comment.

Accepted (12 sites): the placeholder-named inline helpers of sa_modern#2547 (d3d9convrt.c, d3d9dxttex.c, skind3d9.c) and sa_modern#2167
(d3d9rendst.c's `inlined_7fcac0`), gtasa-windows-matching#3's `rwD3D9SetRenderStateInline`, the brackets of sa_modern#2265
(d3d9vertexdeclaration.c, three sites), sa_modern#2975 (-cosAngle), sa_modern#2715's one-matrix blend and sa_modern#2291's CameraSync macros
(bacamera.c, two blocks). The brackets of sa_modern#2715's one-weight blend, sa_modern#2762's macros and sa_modern#2799's two-weight blend are
accepted too; those tags now cover only their volatile reads.

Kept (unreadable): sa_modern#3039's copied tests reached through labels, its `goto join888` and `w`'s dead store
(d3d9dxttex.c); sa_modern#2668's and gtasa-windows-matching#15's volatile reads (d3d9vertexdeclaration.c); the volatile reads of sa_modern#2715, sa_modern#2762 and
sa_modern#2799 (skind3d9generic.c); gtasa-windows-matching#11's empty then-arm (babinwor.c).

**Decided.** The line between the two: a plain form a person would write is readable even when Android or libGTASA
says the text differed (an extra local, a cast, statement or declaration order, brackets, an early return, a do-while,
a written-out inline expansion, a helper or macro, a placeholder name under the naming rule); what is there only to
steer the compiler and that a reader can't follow without the comment stays tagged (pointer arithmetic for members,
`__asm`, `volatile`, pads and probes, dead blocks and dead stores, always-true tests, `goto`s that only shape code, a
nest of redundant bracket pairs). CONTRIBUTING.md has the ruling.

**Next.** The game's folders (Control; Core and the small folders; Vehicles; Renderer, RwStuff and Pipes; Task and Peds;
Audio, FrontEnd, Weapons and Collision) in their own pull requests, then the issues: closed where every site is
accepted, bodies cut down to the kept sites otherwise. Step 2 (rewriting the kept ones) is another agent's.
