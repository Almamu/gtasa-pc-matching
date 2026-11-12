# VC6: an inlined helper's result set in each case, and a case kept apart from the default

Family: shape

**Symptom:** a RenderWare caller that inlines a matched helper (`RwStreamOpen` inlining `_rwStreamInitialize` and its
static per-type initialisers) where the original keeps the helper's result in esi, clears it at the start of some cases
and tests it once after the switch, while the draft returns from each case and VC6 tests eax right there; registers and
the zero/one constants swap roles through the whole function (121 instructions off). The helper itself, compiled out of
line, matches either way, which is why the out-of-line copy can't tell the forms apart.

**Fix:** write the inlined helpers with one result local, `RwStream *result = NULL;` at the declaration, `result =
stream; break;` in each successful case (or after the success test) and a single `return result;`, instead of a
`return` in each case. Both helpers had to change together (each alone: 110 and 106). Score whole-file variants with
`try-func.py <unit> --flags /DNONMATCHING` (1 s per compile) rather than batching renamed copies: VC6's inlining of
statics depends on how many callers they have (`/home/owner/.cache/gtasa-pc/helpers/rw7/uv.py`, which also reports any
matched function of the unit that stops matching).

**Related, also VC6:** a `case` whose body is the same as the `default`'s, written as `case 4: default:` on one body,
loses its jump-table entry and VC6 turns a dense 1..4 switch into a compare chain; give the case its own copy of the
body and VC6 keeps the table and the shared block (`_rwCPUGetCPUName`, 62 instructions -> match). The same as cl 13's
`case 0:` split (#1727).
