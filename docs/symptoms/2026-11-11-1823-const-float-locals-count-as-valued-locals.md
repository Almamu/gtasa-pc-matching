# Const float locals count as valued locals

Family: locals

**Symptom:** a squared distance's x term subtracts its two copies of the same position the other way round
(`fsub [eax]` then `fsub [esi]` where the original has `[esi]` then `[eax]`), the "valued-locals count" family, in a
function that has Android's named constants as `const float` locals. Seen in `CPed::PreRenderAfterTest` (5e65a0, #23):
two `int ddN = 0; ddN++;` probes fixed it, so the count was off by two (or by two modulo four).

**Try:** write the constants as literals. Replacing Android's `const float CAM_DISTANCE_NOT_VISIBLE = 25.0f;` and
`const float SPREAD_RADIUS = 0.08f;` with `25.0f` and `0.08f` at their uses fixed the x term with no probe (either
alone didn't), so a `const float` local with an initialiser counts like any other valued local even though cl folds
its value.
