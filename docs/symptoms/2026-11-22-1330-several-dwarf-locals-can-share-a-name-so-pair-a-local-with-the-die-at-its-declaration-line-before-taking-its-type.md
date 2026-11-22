# Several DWARF locals can share a name, so pair a local with the DIE at its declaration line before taking its type

Family: locals

**Symptom:** you give a local the DWARF's type or `const` by finding the DIE with its name in libGTASA's function, and
the bytes stay the same (`const` on a local is byte-neutral under cl 13,
[11-21-0714](2026-11-21-0714-const-on-a-local-or-a-by-value-parameter-is-byte-neutral-under-cl-13-and-doesnt-change-the-decorated-name.md)),
so nothing tells you the DIE was the wrong one. `CExplosion::AddExplosion` (736a50) has three `dist` DIEs: two
`const float dist` in blocks declared at Explosion.cpp:341 and :471, with no location, and one `float dist` at :941,
located, in the fire loop's innermost block (beside `pos`, 932). loc (#3776) made our fire-loop `dist` const by its
name. rsw6 (#3803) caught it with a declared-type check: row 941 has the subtraction at column 36, which is
`\t\t\t\tfloat dist = CMaths::Abs(pos.z - ...` (Android's text, its :569), and `const` puts it at 42 (line-diff's
"-6 characters before the code").

**Try:** pair our declaration with the DIE whose `decl_line` is the libGTASA line that line-diff maps it to, and only
then compare the type. Explosion.cpp:733 is `float dist` again, same bytes (#3803). tyc (#3809) then checked every
mapped cl 13 function's locals that way (28,271 paired, falling back to neighbouring rows, a unique DIE, same-typed DIEs
or equal counts where no row maps). Same-name DIEs are common: 14 of loc's 97 declaration lines had several
(CreateFirstSubTask's `i`, RenderFogEffect's LoopX/LoopY, RenderStaticShadows' `C`, CastShadowEntityXY's `Point`,
RenderStoredShadows' `ShadowNum`). After #3803 none had the wrong one; the sweep landed two plain types
(CHud::DrawRadar's `i` and CShadows::Init's second `C` as `int32`, where ours had `Int32`). Read a DIE's scope the same
way before moving a declaration into it. A sweep that pairs scopes by name alone also hides a difference until a rename
makes the names agree
([11-21-1436](2026-11-21-1436-a-function-no-sweep-could-splice-is-invisible-to-every-re-sweeps-new-items-so-list-the-never-compared-ones-and-open-them-with-a-view-struct-prelude.md)).
