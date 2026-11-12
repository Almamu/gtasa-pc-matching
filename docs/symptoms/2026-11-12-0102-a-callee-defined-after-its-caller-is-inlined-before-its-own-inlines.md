# A callee defined after its caller is inlined by its uncompiled body, with its own inlines left as calls

Family: calls

**Symptom:** the original has a same-file function's body in place in its caller, but inside that body calls an inline
out of line (`CRenPar::Interpolate`, 6e5280) that the function's own copy inlines. cl refuses the call: the logging
compiler gives the callee `cost78=706`, its size with those inlines already in it, over the limit.

**What it is:** cl compiles a file's functions in order, and scores a call by the callee's compiled cost when the callee
has been compiled already. A callee defined after its caller hasn't been, so the logging compiler shows `cost78=0` and
`go=1`, and the calls inside the inlined body are scored as nested ones (`go=0`, `weighted=-1`) and stay calls. That's
the original's shape. `CWaterLevel::RenderWaterRectangle` (6ec5d0, #1685) matched calling
`SplitWaterRectangleAlongYLine` as Android does, once that function was defined after it, also as Android has it; the
`SplitWaterRectangleAlongXLine` defined above it is called out of line, in the original too. The written-out body
went.

**Try:** where the original inlines a same-file callee but not that callee's own inlines, or calls a function that
the matched build inlines, look at where the callee is defined relative to the caller (Android's order, and the
original's address order: 6ed6d0 comes after 6ec5d0) and move it. `__forceinline`, `inline` and writing the body out
by hand are the forms this makes unnecessary. It solves
[2026-11-08-1159](2026-11-08-1159-callee-body-in-place-with-its-calls-out-of-line.md); #1685 had noted that moving the
definition changed nothing, but on current main, with the call as Android writes it, it does.

**Only in a cycle (2026-11-12, fm14):** the two functions here call each other. Outside a call cycle cl compiles the
callee first whatever the order, so moving it changes nothing:
[2026-11-12-0146](2026-11-12-0146-definition-order-only-counts-inside-a-call-cycle.md).
